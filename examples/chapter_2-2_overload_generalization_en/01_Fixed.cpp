// Example from: playfull_programming_chapter_2-2_overload_generalization_en.md
// Source line: 46
// Build (MSVC): cl /std:c++20 /EHsc /nologo 01_Fixed.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 01_Fixed 01_Fixed.cpp

#include "../common.h"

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

int main() { return 0; }
