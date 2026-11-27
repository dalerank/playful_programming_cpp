// Example from: playfull_programming_chapter_2-3_good_overloads_ru.md
// Source line: 123
// Build (MSVC): cl /std:c++20 /EHsc /nologo 02_write_to_log.cpp
// Build (clang): clang++ -std=c++20 -Wall -o 02_write_to_log 02_write_to_log.cpp

#include "../common.h"

// Один смысл «записать сообщение»: string_view закрывает литерал,
// string и substr без необходимости делать зоопарк перегрузок string/char*.
void write_to_log(std::string_view msg);

void log(std::string_view msg) {
   write_to_log(msg);
}

void example_log() {
   std::string asset = "assets/units/orc_grunt_0007.dds";
   log("frame budget exceeded");
   log(asset);
   log(asset.substr(13, 9));   // orc_grunt
}

int main() { return 0; }
