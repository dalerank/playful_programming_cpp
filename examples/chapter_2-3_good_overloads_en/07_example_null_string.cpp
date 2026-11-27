// Example from: playfull_programming_chapter_2-3_good_overloads_en.md
// Source line: 212
// Build (MSVC): cl /std:c++20 /EHsc /nologo 07_example_null_string.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 07_example_null_string 07_example_null_string.cpp

#include "../common.h"

void example_null_string() {
   // std::string s1(nullptr);   // compiled before C++23, not anymore
   // std::string s2(0);         // and this zero too, it no longer compiles either
   std::string s3("assets/units/orc_grunt_0007.dds");   // and this is how it was meant
}

int main() { return 0; }
