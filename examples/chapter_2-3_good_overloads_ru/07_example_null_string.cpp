// Example from: playfull_programming_chapter_2-3_good_overloads_ru.md
// Source line: 212
// Build (MSVC): cl /std:c++20 /EHsc /nologo 07_example_null_string.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 07_example_null_string 07_example_null_string.cpp

#include "../common.h"

void example_null_string() {
   // std::string s1(nullptr);   // до C++23 собиралось, теперь нет
   // std::string s2(0);         // и этот ноль тоже, теперь тоже не собирается
   std::string s3("assets/units/orc_grunt_0007.dds");   // а так и было задумано
}

int main() { return 0; }
