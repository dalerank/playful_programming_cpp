// Example from: playfull_programming_chapter_2-3_good_overloads_ru.md
// Source line: 146
// Build (MSVC): cl /std:c++20 /EHsc /nologo 03_Vec.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 03_Vec 03_Vec.cpp

#include "../common.h"

// Один смысл «добавить элемент в конец»:
template <typename T>
struct Vec {
   void push_back(const T& value);  // копируем lvalue
   void push_back(T&& value);       // двигаем через std::move(x)
};

// Старый строковый набор (до string_view), тоже один смысл.
// База принимает const char*, обёртка сводится к ней:
void load_asset(const char* path);
void load_asset(const std::string& path) { load_asset(path.c_str()); }

int main() { return 0; }
