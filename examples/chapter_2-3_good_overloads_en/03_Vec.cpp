// Example from: playfull_programming_chapter_2-3_good_overloads_en.md
// Source line: 146
// Build (MSVC): cl /std:c++20 /EHsc /nologo 03_Vec.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 03_Vec 03_Vec.cpp

#include "../common.h"

// One meaning, "append an element to the end":
template <typename T>
struct Vec {
   void push_back(const T& value);  // copy an lvalue
   void push_back(T&& value);       // move via std::move(x)
};

// The old string set (before string_view), also one meaning.
// The base takes const char*, the wrapper reduces to it:
void load_asset(const char* path);
void load_asset(const std::string& path) { load_asset(path.c_str()); }

int main() { return 0; }
