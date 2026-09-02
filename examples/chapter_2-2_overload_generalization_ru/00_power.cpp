// Example from: playfull_programming_chapter_2-2_overload_generalization_ru.md
// Source line: 17
// Build (MSVC): cl /std:c++20 /EHsc /nologo 00_power.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 00_power 00_power.cpp

#include "../common.h"

// Плохое «обобщение»: всё ещё про числа.
// Предусловия по сути: у T есть деление и *= ; показатель любого знака.
template <typename T>
T power(T x, int n) {
   if (n < 0) {          // не обобщается
       x = T{1} / x;     // для int это 0, для матрицы нужна обратная
       n = -n;
   }

   T result = 1;         // литерал 1 подходит не всем T

   while (n--)
       result *= x;

   return result;
}

int main() { return 0; }
