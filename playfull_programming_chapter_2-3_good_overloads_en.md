# Good Overloads

Let us start with a problem again. The team is tuning game balance: `apply_damage(swordsman, 2)` became `apply_damage(swordsman, 2.0f)` because designers wanted fractional damage, but after this edit the swordsman stopped taking away two hit points and started dealing double damage instead, even though only the format of the number changed in the call. The compiler stayed silent even with every warning enabled, because two overloads now live under the name `apply_damage`: one subtracts the given number of hit points, the other multiplies damage by the given factor. The culprit here is the set itself, which now hides different operations under one name.

```text
void apply_damage(Unit& u, int hp);      // subtract this many hit points
void apply_damage(Unit& u, float mult);  // multiply damage by a factor

apply_damage(swordsman, 2);     // int,   minus two hit points
apply_damage(swordsman, 2.0f);  // float, double damage
```

Real projects often hand us imperfect sets of programming interfaces, and the question almost inevitably comes up: how well are they actually designed? Formally the code may be correct, compile, and work, sometimes even fast, yet still remain awkward and "slippery" to use. The problem is that overloads interact directly with the type system and with the call resolution rules, which remain one of the most complex parts of the language. With newer standards the API surface grew richer with rvalue references, `string_view`, and concepts, but the number of ways to "miss" with an overload grew too.

People sometimes joke that a good overload set is the one you wrote (because you understand what you did and how it works), and a bad one is the one somebody else wrote, because now you have to figure out why the compiler picked this overload and not another. As usual, every joke contains a grain of joke, but the quality criteria are quite concrete.

These criteria are well formulated in the `Google C++ Style Guide` and described at length by Titus Winters in Abseil Tip of the Week #148 "Overload Sets", where an overload set is called a convenient "atom" of API design. In essence the rules boil down to one sentence. Overload only if a reader at the call site understands what is happening without first having to figure out which overload is being called. I have long seen similar ideas in the architecture of game codebases, big and small, Unreal Engine and others, and they are valuable because they grew out of real experience writing and maintaining large systems; the "beauty" of Google's style guide is beside the point here.

## Don't hide riddles in code

A developer should not have to solve an overload riddle in their head. If calling a function correctly requires knowing all the subtleties of the language's overload selection rules, understanding template priorities, implicit conversions, and the pitfalls of references versus values, that almost always means poor interface design. The rules themselves are covered in detail in the chapter on name lookup, and knowing them is useful, but needing them at every call is not. A good overload set works intuitively, in the "I look at the function name and immediately understand the meaning" style, without first figuring out which overload fired.

But this rule is for the one who **reads** the set. The one who **designs** it absolutely needs to know the selection order, because not knowing it is how they often shoot themselves in the foot, and the minimum worth keeping in mind is the ranking ladder.

- Exact match. The types agree; small things like array-to-pointer decay and adding `const` go here too.
- Promotion. `char` or `short` to `int`, `float` to `double`.
- Standard conversion. Everything else built in: `int` to `float`, `double` to `int`, pointer to `bool`, pointer to derived to pointer to base.
- User-defined conversion. Whatever your constructor or `operator T` does, for example `const char*` to `std::string`.

```text
===================================================================
OVERLOAD RANKING LADDER
===================================================================

  HIGHEST PRIORITY (the compiler picks the highest rung)
  ▲
  │  ┌─────────────────────────────────────────────────────────────┐
  │  │ 1. EXACT MATCH                                              │
  │  │    • Identical types (float -> float, int -> int)           │
  │  │    • Adding const / volatile (T -> const T&)                │
  │  │    • Array-to-pointer decay (int[5] -> int*)                │
  │  │    • Function-to-pointer decay (void() -> void(*)())        │
  │  └──────────────────────────────┬──────────────────────────────┘
  │                                 ▼
  │  ┌─────────────────────────────────────────────────────────────┐
  │  │ 2. PROMOTION                                                │
  │  │    • Integral: char, short, bool -> int / unsigned int      │
  │  │    • Floating-point: float -> double                        │
  │  │    (always preferred over a standard conversion!)           │
  │  └──────────────────────────────┬──────────────────────────────┘
  │                                 ▼
  │  ┌─────────────────────────────────────────────────────────────┐
  │  │ 3. STANDARD CONVERSION                                      │
  │  │    • Numeric: int <-> float, double -> int, int -> long     │
  │  │    • Pointer to derived -> pointer to base                  │
  │  │    • Any pointer -> void*                                   │
  │  │    • Pointer / number -> bool (the "high" -> true trap!)    │
  │  └──────────────────────────────┬──────────────────────────────┘
  │                                 ▼
  │  ┌─────────────────────────────────────────────────────────────┐
  │  │ 4. USER-DEFINED CONVERSION                                  │
  │  │    • Implicit constructor: const char* -> std::string       │
  │  │    • Single-argument constructor: float -> Decibels         │
  │  │    • Conversion operator: operator T()                      │
  │  └─────────────────────────────────────────────────────────────┘
  ▼
  LOWEST PRIORITY

-------------------------------------------------------------------
AMBIGUITY BOUNDARY:
-------------------------------------------------------------------
  • Two candidates on the SAME rung with no better match:
      void f(int, double);
      void f(double, int);
      f(1, 1);  // ERROR: both need (Exact + Standard), a tie!

  • Arguments pull in opposite directions:
      Candidate A is better on the 1st parameter, B on the 2nd -> C2668
```

```cpp
struct Decibels { Decibels(float gain); };   // a constructor, i.e. user-defined

void set_volume(float gain);      // raw multiplier
void set_volume(Decibels db);     // the same setting in decibels

void example_rungs() {
   set_volume(0.5f);              // exact match, goes to float
   set_volume(Decibels{-6.0f});   // exact match, goes to Decibels
   set_volume(0.5);               // also float, because double to float is
                                  // a standard conversion, while Decibels
                                  // would require a user-defined one
}
```

The promotion rung usually shows up where nobody expects it: write `short damage = 2`, and the call `apply_damage(swordsman, damage)` picks the integer overload, because `short` to `int` is a promotion, while `short` to `float` is merely a standard conversion, one rung lower. Two candidates on the same rung, however, usually mean an ambiguous call and a compilation error.

```text
void apply_damage(Unit& u, int hp);
void apply_damage(Unit& u, float mult);

short damage = 2;
apply_damage(swordsman, damage);   // int, short→int ranks above short→float
```

Four rungs are enough to work through every example in this chapter without opening the standard. In the `load_asset` pair in the next section, a literal goes to the `const char*` overload, because a pointer is an exact match, while `const std::string&` requires a user-defined conversion and therefore ranks lower. And here is a trap that sometimes catches even people who know this ladder. We have a set for engine settings, a value as a string and a value as a flag.

```cpp
// One name, two contracts: a string value and a flag.
void set_option(const char* key, const std::string& value);
void set_option(const char* key, bool on);

void example_options() {
   set_option("vsync", true);              // bool, exact match
   set_option("shadow_quality", "high");   // also bool, because pointer to bool
                                           // is a standard conversion, while
                                           // const char* to string is user-defined
}
```

The second call in the example goes to the flag overload: `"high"` turns into `true`, because a non-null pointer is `true`, and the value is lost entirely. The shadows will now stay whatever they were, yet "visually" there are no errors. There is a compiler warning for such cases, `C4800: Implicit conversion from 'const char *' to bool. Possible information loss`, but it is off by default and only turns on with `/Wall`. A good set gets rid of all of this at once, because it gives no reason to guess, and often a single parameter instead of a pair of overloads is enough.

```cpp
// One meaning, "write a message": string_view covers the literal,
// string, and substr without a zoo of string/char* overloads.
void write_to_log(std::string_view msg);

void log(std::string_view msg) {
   write_to_log(msg);
}

void example_log() {
   std::string asset = "assets/units/orc_grunt_0007.dds";
   log("frame budget exceeded");
   log(asset);
   log(asset.substr(13, 9));   // orc_grunt
}
```

But this collapsing has a price: `string_view` does not own its buffer, and the call `log(asset.substr(13, 9))` is safe only if `write_to_log` keeps nothing and stores nothing beyond the call, since the temporary string is guaranteed to live only until the end of the full expression. As soon as it puts the message into a queue, the `string_view` parameter has to become a `string` again, but that is a topic for another chapter.

## One meaning, different forms

A good set does not have to be "a single function". The standard library is full of sets where the meaning is one and the argument forms differ, and they differ either in call cost or in data representation, while every member of the set keeps the same semantics.

```cpp
// One meaning, "append an element to the end":
template <typename T>
struct Vec {
   void push_back(const T& value);  // copy an lvalue
   void push_back(T&& value);       // move via std::move(x)
};

// The old string set (before string_view), also one meaning.
// The base takes const char*, the wrapper reduces to it:
void load_asset(const char* path);
void load_asset(const std::string& path) { load_asset(path.c_str()); }
```

The performance difference here is far from theoretical. To get visible numbers, take a million `push_back` calls into a `vector<string>`. Let each string be an asset path like `assets/units/orc_grunt_000123.dds`, so this data is guaranteed not to fit into SSO and goes to the heap. A copy through `const T&` takes about 155 ms and a million allocations, while a move through `T&&` takes only nine and a half milliseconds and zero allocations, roughly sixteen times faster. Both overloads have the same semantics, "append to the end", and the call does not change because of it.

> Do not think a million allocations is some sky-high number: on one of my projects, 20 seconds of game time racked up about 3.5 million allocations, which is around three thousand allocations per frame at sixty frames per second. My 155 ms were measured on a single thread where nobody was getting in the allocator's way, but if two allocations come from different threads, one of them will have to stop and wait. Yes... not for long, but it will.

To avoid falling into this trap, keep the semantics of the common contract in mind. The purpose of the whole set should fit into one short phrase like "compare two strings for equality", "raise a value to a power", or "append an element to the end". If explaining an overload requires caveats, comments, or a shaman's drum, then different operations are actually hiding under one name, and such an interface starts misleading people.

## The common contract

Members of one set must share a common contract, so that behavior means the same thing regardless of which version the compiler chose. Differences are acceptable in performance, in data representation, or in how arguments are passed, but not to the point where the reader has to guess which overload fired. The simplest way to break the contract is to gather two operations from different domains under one name. The Core Guidelines cover exactly this case in rule C.163 "Overload only for operations that are roughly equivalent", which is where the example below comes from.

```cpp
struct Gate {};

void open(Gate& g);              // open the gate
void open(const char* path);     // open a file, a different task entirely
```

Another bad example is sprawl within a single domain. The pair `const char*` and `const std::string&` with the meaning "open a save by slot name" is still fine: these are two representations of the same argument. But add `open_save(SaveFile&)` to them, and you get the gate breakage again, because `SaveFile&` is an already existing object and a completely different job. And `bool create_if_missing` changes the contract, because now we are offered an unclear action: create the save or not. The cost of a mistake here is far from cosmetic: opening an existing slot means continuing the game, creating an empty one means showing the player wiped progress, and the call `open_save(slot, flag)` cannot be read without knowing what the flag means. So separate names are better, `create_save` and `open_existing_save`, rather than yet another overload with a "magic" `bool`.

```cpp
struct SaveFile {};

SaveFile open_save(const char* slot);
SaveFile open_save(const std::string& slot);
SaveFile open_save(const char* slot, bool create_if_missing);  // sprawl
```

Now back to the damage balance from the beginning of the chapter. The `apply_damage` set is built on the same pattern as the gates, except that here the domains resemble each other and so do not catch the eye: hit points and a dimensionless multiplier.

```cpp
struct Unit { int hp; };

// One name, two contracts.
void apply_damage(Unit& u, int hp);      // subtract this many hit points
void apply_damage(Unit& u, float mult);  // multiply damage by a factor

void example_damage() {
   Unit swordsman{100};
   apply_damage(swordsman, 2);      // int, minus two hit points
   apply_damage(swordsman, 2.0f);   // float, double damage
   // apply_damage(swordsman, 2.0); // double, both are equally good, the build fails
}
```

The call with `2` goes to the integer overload, the call with `2.0f` to the floating-point one; both fit by type, so you will see neither an error nor a warning. And with `apply_damage(swordsman, 2.0)`, should we come up with such logic, the code stops compiling altogether, because `double` to `int` and `double` to `float` are both standard conversions, which puts both overloads on the same rung. The same two in three forms gives three different outcomes, minus two hit points, double damage, and a compiler refusal, yet at the call site all three look the same and differ only in the form of the literal.

## The atom of design

Winters calls an overload set the atom of API design. That sounds nice until you look at real code. Open your compiler's `<xstring>` and count the signatures, how many overloads the members of `std::basic_string` have. `replace` has fourteen, `insert` eleven, `assign` ten, `append` nine, and `compare` nine as well. There is no point adding these numbers up, these are five independent sets under five names, but it still looks monstrous. Some of them are templates for `string_view`-like types, some take a pair of iterators, some a pointer with a length.

Frankly, dear committee, this is a disaster, and the reader at the call site should be drowning in guesswork. But they do not drown, thanks to a narrow and well-established practice: all fourteen `replace` overloads simply replace one piece of a string with another piece and differ only in how that piece is specified. So Google's rule forbids different contracts under one name, but the width of a set is not forbidden by itself, and the standard library is wide but does not break the contract. What a real mistake in a set costs is visible, again, in the standard: until `C++23` the `std::string` constructor accepted a null pointer too and then computed the length of such a string with `strlen`, which led to undefined behavior. It was fixed with yet another overload that exists only to forbid construction from null.

```cpp
void example_null_string() {
   // std::string s1(nullptr);   // compiled before C++23, not anymore
   // std::string s2(0);         // and this zero too, it no longer compiles either
   std::string s3("assets/units/orc_grunt_0007.dds");   // and this is how it was meant
}
```

If you uncomment the first two lines, on `/std:c++20` the code compiled without errors and crashed at runtime, while on `/std:c++latest` the first gives `C2280` about referencing the deleted function `basic_string(std::nullptr_t)`, and the second `C2668` about an ambiguous call, because a deleted overload takes part in selection on equal terms with the others and conflicts with `const char*`. In the `<xstring>` header both of these lines, the deleted constructor and the deleted `operator=`, sit under `#if _HAS_CXX23`. Now you know what fixing an overload set in the standard can look like: they simply add a member whose only job is to never let itself be chosen.

## The puzzles are not over...

I will not give a list of rules right now; that is the last puzzle of the chapter. If the chapter worked, you can already name them yourself, which is far more useful than a ready-made checklist. Now put the book down and try to formulate at least two in your own words, building on the ranking ladder, the gates, and the saves. My five-point checklist will come a bit later, in the chapter "How to Do Better", where you can compare your formulations with mine, and in the next chapter we will take apart some deliberately bad sets and what is wrong with the overloads around `std::filesystem`.
