// Example from: playfull_programming_chapter_2-3_good_overloads_en.md
// Source line: 81
// Build (MSVC): cl /std:c++20 /EHsc /nologo 00_Decibels.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 00_Decibels 00_Decibels.cpp

#include "../common.h"

struct Decibels { Decibels(float gain); };   // a constructor, i.e. user-defined

void set_volume(float gain);      // raw multiplier
void set_volume(Decibels db);     // the same setting in decibels

void example_rungs() {
   set_volume(0.5f);              // exact match, goes to float
   set_volume(Decibels{-6.0f});   // exact match, goes to Decibels
   set_volume(0.5);               // also float, because double to float is
                                  // a standard conversion, while Decibels
                                  // would require a user-defined one
}

int main() { return 0; }
