// Example from: playfull_programming_chapter_2-3_good_overloads_ru.md
// Source line: 179
// Build (MSVC): cl /std:c++20 /EHsc /nologo 05_SaveFile.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 05_SaveFile 05_SaveFile.cpp

#include "../common.h"

struct SaveFile {};

SaveFile open_save(const char* slot);
SaveFile open_save(const std::string& slot);
SaveFile open_save(const char* slot, bool create_if_missing);  // расползание

int main() { return 0; }
