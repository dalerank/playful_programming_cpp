// Example from: playfull_programming_chapter_2-2_overload_generalization_en.md
// Source line: 90
// Build (MSVC): cl /std:c++20 /EHsc /nologo 02_power.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 02_power 02_power.cpp

#include "../common.h"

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

int main() { return 0; }
