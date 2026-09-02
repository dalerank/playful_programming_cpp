// Example from: playfull_programming_chapter_2-2_overload_generalization_en.md
// Source line: 168
// Build (MSVC): cl /std:c++20 /EHsc /nologo 05_Fixed.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 05_Fixed 05_Fixed.cpp

#include "../common.h"

template <typename T>
T power(T base, unsigned n, T result) {
    while (n--) result *= base;
    return result;
}

template <typename T, typename Op>
T power(T base, unsigned n, T result, Op op) {
    while (n--) result = op(result, base);
    return result;
}

struct Fixed { int32_t raw; };
Fixed& operator*=(Fixed& a, Fixed b) {
    a.raw = (int32_t)(((int64_t)a.raw * b.raw) >> 16);
    return a;
}

void quiz() {
    Fixed per_stack{(int32_t)(1.1 * 65536)};        // +10% per stack, raw 72089

    // 1. What will this print?
    Fixed m = power(per_stack, 13, Fixed{1});
    printf("raw=%d\n", m.raw);

    // 2. What will s contain?
    std::string s = power(std::string("ab"), 3, std::string{}, std::plus<>{});

    // 3. Will this compile, and if so, what will it compute?
    int v = power(2, 10, 1, std::minus<int>{});
}

int main() { return 0; }
