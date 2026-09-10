// Example from: playfull_programming_chapter_1-6_regularity_ru.md
// Source line: 319
// Build (MSVC): cl /std:c++20 /EHsc /nologo 05_Loot.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 05_Loot 05_Loot.cpp

#include "../common.h"

struct Loot {
    int gold;
    int ammo;
    auto operator<=>(const Loot&) const = default;
};

struct Enemy {
    int  id;
    int  dmg;
    Loot loot;                     // лут внутри, а не за указателем

    // Копирование, присваивание и конструктор по умолчанию компилятор
    // напишет сам и напишет правильно, потому что все поля уже ведут
    // себя как значения. Сравнение тоже, и тоже одной строкой.
    auto operator<=>(const Enemy&) const = default;
};

// Та самая проверка, которая на прошлом Enemy падала.
static_assert(regular<Enemy>);
static_assert(totally_ordered<Enemy>);

// Равенство теперь про содержимое, а не про адреса.
static_assert(Enemy{7, 40, {100, 30}} == Enemy{7, 40, {100, 30}});
static_assert(Enemy{7, 40, {100, 30}} != Enemy{7, 40, {100, 29}});

// И тот самый сортировщик целей из начала главы. Сортируем значения,
// а не указатели, поэтому добивать сравнение адресами больше негде.
long long resolve_targets(vector<Enemy>& v) {
    sort(v.begin(), v.end(), [](const Enemy& a, const Enemy& b) {
        if (a.dmg != b.dmg) return a.dmg > b.dmg;
        return a.id < b.id;        // <- значение, а не адрес
    });
    long long acc = 0;
    for (const Enemy& e : v) acc = acc * 31 + e.id;   // та же свёртка
    return acc;
}

int main() { return 0; }
