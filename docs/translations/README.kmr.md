# RichTerm 1.0.0

RichTerm pirtûkxaneyeke serbixwe û header-only ya C++20 ye ji bo çêkirina derketina rengîn a termînalê. Taybetmendî: Console, BBCode, format strings, table, panel, tree, columns, layout, progress, status û logging.

## Avakirin û ceribandin

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Mînakek bilez

```cpp
#include <richterm/richterm.hpp>
int main() {
    richterm::Console console;
    console.print("Hello [bold cyan]RichTerm[/]!");
    console.print("number={:,} ratio={:.1%}", 123456789, 0.875);
}
```

Ji bo API û rêzimana formatkirinê READMEya sereke û pelên `docs/` bixwînin. C++20 û CMake 3.20+ pêwîst in; pêdiviyên derveyî tune ne.

## Guhertinên 1.0.0
Rengên 24-bit RGB/Hex, Blink, rengkirina rêzikên Tree û nîşandana Matrix-a çargoşe hatine zêdekirin. Ji bo API û rêberiya sazkirinê ya tevahî READMEya Îngilîzî bibînin.
