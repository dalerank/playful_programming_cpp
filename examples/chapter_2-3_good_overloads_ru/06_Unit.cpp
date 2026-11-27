// Example from: playfull_programming_chapter_2-3_good_overloads_ru.md
// Source line: 189
// Build (MSVC): cl /std:c++20 /EHsc /nologo 06_Unit.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 06_Unit 06_Unit.cpp

#include "../common.h"

struct Unit { int hp; };

// Одно имя, два контракта.
void apply_damage(Unit& u, int hp);      // отнять столько единиц здоровья
void apply_damage(Unit& u, float mult);  // умножить урон на множитель

void example_damage() {
   Unit swordsman{100};
   apply_damage(swordsman, 2);      // int, минус две единицы
   apply_damage(swordsman, 2.0f);   // float, урон вдвое
   // apply_damage(swordsman, 2.0); // double, оба варианта равно хороши, сборка упадёт
}

int main() { return 0; }
