# RichTerm 1.0.0

RichTerm — независимая header-only библиотека C++20 для форматированного цветного вывода в терминал. Возможности: Console, BBCode-разметка, строки формата, таблицы, панели, деревья, колонки, Layout, Progress, Status и Logging.

## Сборка и тесты

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Быстрый пример

```cpp
#include <richterm/richterm.hpp>
int main() {
    richterm::Console console;
    console.print("Hello [bold cyan]RichTerm[/]!");
    console.print("number={:,}, ratio={:.1%}", 123456789, 0.875);
}
```

Требуются C++20 и CMake 3.20 или новее. Сторонние runtime-зависимости отсутствуют. Полная документация API и спецификация форматирования находятся в основном README и каталоге `docs/`.

## Изменения в 1.0.0
Добавлены 24-битные цвета RGB/Hex, Blink, настройка цвета линий Tree и отображение прямоугольной Matrix. Полная документация API и установки приведена в английском README.
