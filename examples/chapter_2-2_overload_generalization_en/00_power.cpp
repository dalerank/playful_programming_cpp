// Example from: playfull_programming_chapter_2-2_overload_generalization_en.md
// Source line: 17
// Build (MSVC): cl /std:c++20 /EHsc /nologo 00_power.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 00_power 00_power.cpp

#include "../common.h"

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

int main() { return 0; }
