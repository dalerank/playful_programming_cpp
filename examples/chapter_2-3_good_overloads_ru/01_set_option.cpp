// Example from: playfull_programming_chapter_2-3_good_overloads_ru.md
// Source line: 108
// Build (MSVC): cl /std:c++20 /EHsc /nologo 01_set_option.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 01_set_option 01_set_option.cpp

#include "../common.h"

// Одно имя, два контракта, строковое значение и флаг.
void set_option(const char* key, const std::string& value);
void set_option(const char* key, bool on);

void example_options() {
   set_option("vsync", true);              // bool, точное совпадение
   set_option("shadow_quality", "high");   // тоже bool, потому что указатель в bool
                                           // это стандартное преобразование, а
                                           // const char* в string пользовательское
}

int main() { return 0; }
