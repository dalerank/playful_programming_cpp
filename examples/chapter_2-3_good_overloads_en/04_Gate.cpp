// Example from: playfull_programming_chapter_2-3_good_overloads_en.md
// Source line: 170
// Build (MSVC): cl /std:c++20 /EHsc /nologo 04_Gate.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 04_Gate 04_Gate.cpp

#include "../common.h"

struct Gate {};

void open(Gate& g);              // open the gate
void open(const char* path);     // open a file, a different task entirely

int main() { return 0; }
