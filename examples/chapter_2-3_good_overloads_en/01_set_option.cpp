// Example from: playfull_programming_chapter_2-3_good_overloads_en.md
// Source line: 108
// Build (MSVC): cl /std:c++20 /EHsc /nologo 01_set_option.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 01_set_option 01_set_option.cpp

#include "../common.h"

// One name, two contracts: a string value and a flag.
void set_option(const char* key, const std::string& value);
void set_option(const char* key, bool on);

void example_options() {
   set_option("vsync", true);              // bool, exact match
   set_option("shadow_quality", "high");   // also bool, because pointer to bool
                                           // is a standard conversion, while
                                           // const char* to string is user-defined
}

int main() { return 0; }
