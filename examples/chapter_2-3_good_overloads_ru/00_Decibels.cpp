// Example from: playfull_programming_chapter_2-3_good_overloads_ru.md
// Source line: 81
// Build (MSVC): cl /std:c++20 /EHsc /nologo 00_Decibels.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 00_Decibels 00_Decibels.cpp

#include "../common.h"

struct Decibels { Decibels(float gain); };   // конструктор, то есть пользовательское

void set_volume(float gain);      // сырой множитель
void set_volume(Decibels db);     // те же настройки в децибелах

void example_rungs() {
   set_volume(0.5f);              // точное совпадение, уходит во float
   set_volume(Decibels{-6.0f});   // точное совпадение, уходит в Decibels
   set_volume(0.5);               // тоже float, потому что double в float это
                                  // стандартное преобразование, а Decibels
                                  // потребовал бы пользовательского
}

int main() { return 0; }
