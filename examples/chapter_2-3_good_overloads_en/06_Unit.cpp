// Example from: playfull_programming_chapter_2-3_good_overloads_en.md
// Source line: 189
// Build (MSVC): cl /std:c++20 /EHsc /nologo 06_Unit.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 06_Unit 06_Unit.cpp

#include "../common.h"

struct Unit { int hp; };

// One name, two contracts.
void apply_damage(Unit& u, int hp);      // subtract this many hit points
void apply_damage(Unit& u, float mult);  // multiply damage by a factor

void example_damage() {
   Unit swordsman{100};
   apply_damage(swordsman, 2);      // int, minus two hit points
   apply_damage(swordsman, 2.0f);   // float, double damage
   // apply_damage(swordsman, 2.0); // double, both are equally good, the build fails
}

int main() { return 0; }
