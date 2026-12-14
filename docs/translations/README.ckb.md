# RichTerm 1.0.0

RichTerm کتێبخانەیەکی C++20 ـی سەربەخۆ و header-only ـە بۆ دەرخستنی دەرئەنجامی ڕەنگاوڕەنگ لە ترمیناڵ. تایبەتمەندییەکانی بریتین لە Console، BBCode، Format String، خشتە، Panel، Tree، Columns، Layout، Progress، Status و Logging.

## دامەزراندن و تاقیکردنەوە

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## نموونەی خێرا

```cpp
#include <richterm/richterm.hpp>
int main() {
    richterm::Console console;
    console.print("سڵاو [bold cyan]RichTerm[/]!");
    console.print("ژمارە={:,} ڕێژە={:.1%}", 123456789, 0.875);
}
```

بۆ وردەکاری API و فۆرماتکردن، READMEی سەرەکی و `docs/` ببینە. ئەم وەشانە C++20 و CMake 3.20+ پێویست دەکات و هیچ پێداویستییەکی دەرەکی نییە.

## گۆڕانکارییەکانی 1.0.0
ڕەنگی ٢٤-bit RGB/Hex، Blink، ڕەنگکردنی هێڵەکانی Tree و پیشاندانی Matrixی چوارگۆشە زیاد کراون. بۆ API و ڕێنمایی دامەزراندنی تەواو READMEی ئینگلیزی ببینە.
