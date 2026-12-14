# RichTerm 1.0.0 — کتابخانهٔ نمایش حرفه‌ای خروجی ترمینال در C++

**RichTerm** یک کتابخانهٔ مستقل و Header-only مبتنی بر C++20 برای خروجی رنگی و قالب‌بندی‌شدهٔ ترمینال است. این پروژه با الهام از تجربهٔ کاربری [Rich در Python](https://github.com/Textualize/rich) و گردش‌کار رنگ و قالب‌بندی [ColormaCpp](https://github.com/VahedCivil/ColormaCpp) به‌صورت مستقل پیاده‌سازی شده است.

## قابلیت‌ها

- `Console`، رنگ ANSI، BBCode تو در تو و Rule.
- Format String با Alignment، Fill، Sign، Zero Padding، Grouping، Precision، مبناهای عددی و درصد.
- جدول Unicode، Panel، Tree با رنگ خطوط راهنما، Columns چندخطی، Matrix مستطیلی و Layout.
- رنگ‌های ۲۴ بیتی RGB و Hex شش‌رقمی برای Foreground و Background و ویژگی Blink با محدودیت پشتیبانی ترمینال.
- Progress چندوظیفه‌ای و Status Spinner با نرخ Refresh کمتر و مناسب‌تر.
- Logging با Timestamp و سطوح Trace، Debug، Info، Warning، Error و Critical.
- قالب‌بندی تاریخ، زمان و مدت با `std::chrono`.
- پکیج CMake و هدرهای مستقل؛ بدون وابستگی Runtime به کتابخانه‌های ثالث.

## ساخت و تست

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## نمونهٔ سریع

```cpp
#include <richterm/richterm.hpp>
int main() {
    richterm::Console console;
    console.print("Hello [bold cyan]RichTerm[/]!");
    console.print("عدد={:,}، درصد={:.1%}", 123456789, 0.875);
}
```

## مرجع Format String

قالب کلی: `[[fill]align][sign][#][0][width][grouping][.precision][type]`. ترازها `<` و `>` و `^` و `=`، جداکننده‌ها `,` و `_`، و نوع‌های عدد صحیح `d/x/X/o/b/B/c` هستند. نوع‌های اعشاری `f/F/e/E/g/G/a/A/%` و نوع رشته `s` هستند. فیلدها به‌صورت خودکار و از چپ به راست آرگومان می‌گیرند؛ فیلد نام‌دار و شماره‌دار پشتیبانی نمی‌شود. جزئیات و محدودیت‌ها در [FORMAT_SPECIFIERS.md](../FORMAT_SPECIFIERS.md) آمده است.

## تغییرات نسخهٔ 1.0.0

قابلیت Theme و Style Preset در نسخهٔ 1.0.0 خارج از محدودهٔ API است. نسخهٔ 1.0.0 علاوه بر امکانات قبلی، رنگ‌های ۲۴ بیتی RGB/Hex، ویژگی Blink، رنگ خطوط راهنمای Tree و نمایش Matrix مستطیلی را اضافه می‌کند. `SetColor()`، رنگ‌آمیزی مستقیم و BBCode همچنان پشتیبانی می‌شوند. برای جزئیات کامل و دقیق API به README انگلیسی و API Reference مراجعه کنید.

برای مرجع کامل API و مثال‌ها، README انگلیسی و پوشهٔ `docs/` را ببینید.
