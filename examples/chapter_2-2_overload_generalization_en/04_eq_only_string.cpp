// Example from: playfull_programming_chapter_2-2_overload_generalization_en.md
// Source line: 139
// Build (MSVC): cl /std:c++20 /EHsc /nologo 04_eq_only_string.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 04_eq_only_string 04_eq_only_string.cpp

#include "../common.h"

// A single convenient signature for all use cases.
bool eq_only_string(const std::string& a, const std::string& b) {
    return a == b;
}

int hits_via_temporary(const std::vector<std::string>& names, const char* want) {
    int hits = 0;
    for (const auto& n : names)
        if (eq_only_string(n, want))   // literal -> temporary string on every name
            ++hits;
    return hits;
}

int hits_via_overload(const std::vector<std::string>& names, const char* want) {
    int hits = 0;
    for (const auto& n : names)
        if (n == want)                 // string == const char*, no temporary
            ++hits;
    return hits;
}

int main() { return 0; }
