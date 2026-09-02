# Overload Generalization

Level loading in a mobile project suddenly began taking more than five seconds, triggering metric alerts and prompting QA to file an investigation ticket. In the profiler, engineers found memory allocations that had no business being there: no new objects were introduced into the loader, but a flood of small allocations showed up during asset name comparisons. This pointed back to a commit that collapsed name comparisons into a single convenient signature and deleted the old overloads. There was less code, the logical meaning of the comparison had not changed, yet level load times spiked. To unpack why, let us examine just how convenient "convenient" signatures really are.

We already have an algorithm, and it is even a template: `pow_fast_careful` from the previous chapter accepts any `T` up to and including a matrix. But a template is not yet a generalization, because internally it still assumes certain properties of the type. Assumptions often misbehave in unexpected ways, as we already saw with `Fixed`, so now we need to figure out what must be extracted outside. For illustration, a simple "multiply accumulator n times" scheme serves better than `pow_fast`, because right now our focus is on identities, preconditions, and overload sets rather than logarithmic complexity.

You could simply replace the concrete type with a template parameter `T` and call it a day. Formally the code becomes a template, but it does not become "general," and almost immediately you realize this is only a superficial generalization rather than a real one.

Take a negative exponent, for instance. For numbers, you invert the base and flip the sign of the exponent as in any textbook. But `T{1} / x` for integers is not an "inversion" at all and simply truncates to zero; for a matrix it requires an inverse, which a singular matrix lacks entirely; and for a type without division the line will not compile in the first place. The naive solution becomes a source of bugs, and as we will see, an algorithm that starts from types remains tightly coupled to those concrete data types for the rest of its life.

## The neutral element problem

The second issue is more serious and sits in the initialization of the result. As long as we work with integers and floats, unity appears naturally, but outside scalar arithmetic that stops working. For a matrix, the identity is an identity matrix (whose exact dimension depends on runtime size), for complex numbers it is `1 + 0i`, and for a custom type only the type's author knows what it is. The algorithm itself neither should nor can know what value acts as the multiplicative identity.

```cpp
// Bad "generalization": still all about numbers.
// Implicit preconditions: T supports division and *= ; exponent of any sign.
template <typename T>
T power(T x, int n) {
   if (n < 0) {          // does not generalize
       x = T{1} / x;     // for int this is 0; for matrices requires inverse
       n = -n;
   }

   T result = 1;         // literal 1 does not fit all T

   while (n--)
       result *= x;

   return result;
}
```

One might reach for a global function like `identity(T)` that returns the identity for a type, and similar solutions were tried in the past. SGI STL, from which much of today's standard library grew, included `identity_element(op)` returning the identity for an operation, with overloads for addition and multiplication, alongside `power(x, n, monoid_op)` which invoked `identity_element(monoid_op)` when given a zero exponent. Neither made it into the standard, though they survived as extensions in `libstdc++` as `__gnu_cxx::power` in header `<ext/numeric>`. Identity was tied to the operation rather than the type, yet still required writing an overload per operation, meaning a global convention works only as long as operations remain few.

## Neutral element passed from outside

The standard library solves this differently: instead of guessing the identity inside the algorithm with various tricks, it expects the identity to be passed from the outside along with the initial accumulator value. That is how `std::accumulate` and `std::ranges::fold_left` are designed, where the caller specifies both the operation and the initial value, while the algorithm only drives the loop.

An STL algorithm is not a gentle nurse padding your mistakes with pillows; it is a hundred-ton lathe, and feeding it an incorrectly sized blank simply yields scrap with nobody stepping in to stop you. In a release build, the algorithm will not even validate input arguments: if you pass iterators from two different arrays, it will iterate through them and end up wherever undefined behavior takes it.

Preconditions are documented in the standard, and the caller is responsible for upholding them; asserts, if present at all, exist only in debug modes of particular implementations. The algorithm's job is to execute a sequence of operations, leaving argument preparation, identity values, and starting states to the caller.

```cpp
// Computes result * base^n (when result is multiplicative identity, this is base^n).
// Preconditions: T supports *= ; caller provided a meaningful result;
// loop runs n times (like n steps of accumulate with a binary operation).
template <typename T>
T power(T base, unsigned n, T result) {
   while (n--)
       result *= base;

   return result;
}

struct Fixed { int32_t raw; };                 // 16.16 from previous chapters
struct Mat2  { int a, b, c, d; };              // grid rotations

Fixed& operator*=(Fixed& a, Fixed b) {
    a.raw = (int32_t)(((int64_t)a.raw * b.raw) >> 16);
    return a;
}

Mat2& operator*=(Mat2& m, Mat2 n) {
    return m = Mat2{m.a * n.a + m.b * n.c, m.a * n.b + m.b * n.d,
                    m.c * n.a + m.d * n.c, m.c * n.b + m.d * n.d};
}

void neutral_from_outside() {
    printf("%u\n", power(2u, 10, 1u));                  // 1024, identity is 1u

    Fixed per_stack{(int32_t)(1.1 * 65536)};            // +10% per stack
    Fixed mult = power(per_stack, 13, Fixed{65536});    // unity is raw 65536
    printf("raw=%d\n", mult.raw);                       // raw=226210, multiplier 3.4517

    Mat2 rot{0, -1, 1, 0};                              // 90-degree rotation
    Mat2 r4 = power(rot, 4, Mat2{1, 0, 0, 1});          // identity is {1, 0, 0, 1}
    printf("{%d %d %d %d}\n", r4.a, r4.b, r4.c, r4.d);  // {1 0 0 1}, not {1 0 0 0}
}
```

That completes the fix for the function from the opening of the previous chapter. The damage multiplier is computed by the exact same code; unity is simply supplied externally, yielding `raw == 226210` (3.4517) instead of `raw == 1` (0.0000153). A 90-degree rotation to the fourth power finally yields the identity matrix rather than the `{1, 0, 0, 0}` projector. Yet the algorithm learned nothing new about `Fixed` or `Mat2`; it still only knows `*=`. The loop itself did not change by a single line, and the list of requirements on the type shrank to two points: `*=` exists, and the caller provides a meaningful initial `result`.

## Operation also from outside

Once identity moves outside, multiplication naturally wants to follow. The algorithm drives a loop and applies some binary operation; what that operation is, the algorithm has no need to know.

```cpp
// n times: result = op(result, base).
// Preconditions: op is callable as (T,T)->T; for "algebraic" power
// op is typically associative, result is the identity with respect to op.
template <typename T, typename Op>
T power(T base, unsigned n, T result, Op op) {
   while (n--)
       result = op(result, base);

   return result;
}

void op_from_outside() {
    printf("%d\n", power(2, 10, 1, std::multiplies<int>{}));  // 1024, standard power
    printf("%d\n", power(5, 3, 0, std::plus<int>{}));         // 15, addition instead of multiplication
}
```

With addition and zero as identity, the exact same loop computes the product of 5 and 3 rather than a power. Nothing specific to exponentiation remains inside, and `power` turns into `std::accumulate` over a sequence of n identical elements. We removed assumptions one by one until none were left, and what remained proved "more general" than our starting algorithm. We wrote `power` three times in this chapter, all under the same name, and the overload set assembled itself in passing as we stripped assumptions from the algorithm. Next we will see what happens when such a set is designed intentionally, and what happens when it is not designed at all.

## Overload set instead of a single signature

A template is one way to let a single name work across many types when there is a single implementation and everything it cannot know is delegated to parameters. The opposite approach provides multiple implementations, letting the compiler select the right one based on argument forms; this is needed where a general form is correct but expensive.

Take `std::string` and `operator==`: you can accept two strings by reference and compare them via `compare`. That code is correct and clear, but its overload set is too narrow: one signature for all use cases. The problem itself has no universally accepted name, but its remedy does: in API design discussions, this is called designing an overload set.

Trouble begins once we step beyond the ideal scenario. In real code, strings are compared against all sorts of types, and rarely against other strings exclusively. One operand might be a string literal on either the left or right side, such as `"assets/units/orc_grunt_01.dds"`, or a `const char*` pointer from a C interface. If we have only one version of the operator taking two `std::string` references, the compiler is forced to perform an implicit conversion.

The literal turns into a temporary string object, which must calculate its length, allocate or copy its data, and die almost immediately. For a short literal like `"hp"`, SSO absorbs the cost by keeping the string inside the object's inline buffer, but a 29-character asset path exceeds SSO buffers entirely, adding an allocator round trip for every single comparison.

Replacing `operator new` with a counter reveals that on my machine, comparing through a temporary string costs one heap allocation, whereas the same comparison with a `const char*` overload allocates zero bytes. Semantically the program remains correct in both cases, but we incur hidden overhead masked by a "convenient" call. Because the call looks harmless even when dynamic allocation happens under the hood, the bug goes unnoticed until it shows up in a profiler.

Here the power of an overload set becomes apparent: instead of a single catch-all operator, the library provides a set. The classic core for `std::string` was string with string, string with C-string, and C-string with string, all meaning the exact same thing (equality of contents) without superfluous temporary `string` objects. In `C++20` this set was trimmed significantly: where `std::string` once had eighteen non-member comparison functions (six operators `==`, `!=`, `<`, `>`, `<=`, `>=` across three forms each), only four remain today: `==` with string and `const char*`, plus `<=>` in the same two forms.

Nothing important was lost; the language simply learned to synthesize the rest. If `a == b` fails lookup, it tries `b == a` (eliminating `const char*` on the left), derives `!=` from negated `==`, and generates `<, <=, >, >=` from `<=>`. The idea remains unchanged: match the overload to the argument form without altering meaning, except now language rules handle what previously required eighteen functions in a header.

```cpp
// Core overload set before C++20 (this is just ==; other five operators mirrored it):
bool operator==(const std::string& a, const std::string& b);
bool operator==(const char* a, const std::string& b);
bool operator==(const std::string& a, const char* b);
// In C++20, const char* on the left is replaced by rewriting a == b to b == a

// Result: s == "assets/units/orc_grunt_01.dds" routes to string == const char*
// without a temporary string, comparing the string buffer directly with the literal
```

How expensive an API design mistake can be is easy to measure. Take the problem of looking up an asset by name in a level manifest:

```cpp
// A single convenient signature for all use cases.
bool eq_only_string(const std::string& a, const std::string& b) {
    return a == b;
}

int hits_via_temporary(const std::vector<std::string>& names, const char* want) {
    int hits = 0;
    for (const auto& n : names)
        if (eq_only_string(n, want))   // literal -> temporary string on every name
            ++hits;
    return hits;
}

int hits_via_overload(const std::vector<std::string>& names, const char* want) {
    int hits = 0;
    for (const auto& n : names)
        if (n == want)                 // string == const char*, no temporary
            ++hits;
    return hits;
}
```

A manifest of five thousand names evaluated over two hundred passes yields one million comparisons. On my machine, this takes 124 ms via temporary strings and 9.8 ms via the `const char*` overload. Per comparison, that is 124 nanoseconds versus 10 nanoseconds, a 12.5x difference spent entirely on creating and destroying temporary objects. Now we can return to the loading stall from the opening: the manifest was large, assets were plentiful, and the loader was trapped in a single convenient overload that triggered an avalanche of allocations. That is why level load time spiked after a seemingly clean refactoring. You likely encounter string comparisons like this every day in your own codebase, yet the simplest universal signature is not always the best.

## Quizzes

A mini-quiz on what happens when algorithms are designed from types. For each snippet, decide whether the code compiles, and if so, what it computes. Analysis follows immediately below.

```cpp
template <typename T>
T power(T base, unsigned n, T result) {
    while (n--) result *= base;
    return result;
}

template <typename T, typename Op>
T power(T base, unsigned n, T result, Op op) {
    while (n--) result = op(result, base);
    return result;
}

struct Fixed { int32_t raw; };
Fixed& operator*=(Fixed& a, Fixed b) {
    a.raw = (int32_t)(((int64_t)a.raw * b.raw) >> 16);
    return a;
}

void quiz() {
    Fixed per_stack{(int32_t)(1.1 * 65536)};        // +10% per stack, raw 72089

    // 1. What will this print?
    Fixed m = power(per_stack, 13, Fixed{1});
    printf("raw=%d\n", m.raw);

    // 2. What will s contain?
    std::string s = power(std::string("ab"), 3, std::string{}, std::plus<>{});

    // 3. Will this compile, and if so, what will it compute?
    int v = power(2, 10, 1, std::minus<int>{});
}
```

**The first prints** `raw=1`

That represents a multiplier of 0.0000153, the zero damage from the previous chapter. Even though the neutral element was passed externally, that alone guarantees nothing, because `Fixed{1}` is 2⁻¹⁶. Moving the identity outside does not protect against supplying the wrong identity.

**The second places** `ababab` **into** `s`

A monoid is not restricted to numbers and can exponentiate strings just as well; the neutral element is also a string (the empty one), producing concatenated `ab`. This also demonstrates that commutativity is unnecessary: string concatenation is non-commutative, yet the result is correct.

**The third compiles and computes -19**

`std::minus<int>` syntactically matches `op(result, base)`, but "power" via subtraction is meaningless because subtraction is neither associative nor possessing an identity. The result evaluates as 1 - 2 - 2 ten times, or 1 - 20. No static check catches this: the argument forms are valid, but the semantics are broken.

## What this means for your interfaces

- Do not invent identity elements inside algorithms. `T{1}` for `Fixed` compiles into 2⁻¹⁶, for rotation matrices into a projector, and `T result = 1` for aggregates will not compile at all; an assumed unity wreaks havoc from a single line.
- A global convention like `identity(T)` scales poorly, and even if introduced, overloads must be written for every operation.
- A precondition check that fails to generalize is a sign that the algorithm started from types.
- Write preconditions alongside the template as an explicit list, not a casual "needs `*=`". A list reads as a contract, whereas "needs `*=`" invites types that calculate nonsense.
- A narrow overload set breaks nothing syntactically, but hides computational cost.

Keeping this in mind turns generic code from a template puzzle into intentional interface design. There is an old joke about a QA engineer walking into a bar; though not written about overloads, it fits remarkably well.

> A QA engineer walks into a bar. Orders a beer. Orders 0 beers. Orders 99999999999 beers. Orders a lizard. Orders -1 beers. Orders `ueicbksjdhd`.
>
> The first real customer walks into the bar and asks where the bathroom is. The bar bursts into flames and burns to the ground.
>
> Brenan Keller (2018)

A real customer arrived with a request the bar never anticipated, while the tester only probed the edge cases. `eq_only_string` from the previous section is that exact bar: it compares two strings, empty strings, megabyte-long strings, and then a normal caller arrives with a string literal in hand, turning every comparison into an allocator trip. To avoid owning such a bar, in the next chapter we will look at what makes an overload set good and how to anticipate the types callers will bring to you.
