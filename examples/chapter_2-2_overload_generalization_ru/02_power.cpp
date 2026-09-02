// Example from: playfull_programming_chapter_2-2_overload_generalization_ru.md
// Source line: 90
// Build (MSVC): cl /std:c++20 /EHsc /nologo 02_power.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 02_power 02_power.cpp

#include "../common.h"

// n раз: result = op(result, base).
// Предусловия: op применим к (T,T)->T; для «алгебраической» степени
// op обычно ассоциативен, result это нейтраль относительно op.
template <typename T, typename Op>
T power(T base, unsigned n, T result, Op op) {
   while (n--)
       result = op(result, base);

   return result;
}

void op_from_outside() {
    printf("%d\n", power(2, 10, 1, std::multiplies<int>{}));  // 1024, обычная степень
    printf("%d\n", power(5, 3, 0, std::plus<int>{}));         // 15, сложение вместо умножения
}

int main() { return 0; }
