# RichTerm 1.0.0

RichTerm ist eine eigenständige, header-only C++20-Bibliothek für formatierte und farbige Terminalausgaben. Enthalten sind Console, BBCode-Markup, Formatstrings, Tabellen, Panels, Tree, Columns, Layout, Progress, Status und Logging.

## Bauen und testen

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Schnellstart

```cpp
#include <richterm/richterm.hpp>
int main() {
    richterm::Console console;
    console.print("Hallo [bold cyan]RichTerm[/]!");
    console.print("Zahl={:,}, Anteil={:.1%}", 123456789, 0.875);
}
```

Voraussetzungen: C++20 und CMake 3.20 oder neuer. Es werden keine Drittanbieter-Abhängigkeiten benötigt. Die vollständige API- und Formatreferenz steht in der englischen Hauptdokumentation und unter `docs/`.

## Änderungen in 1.0.0
Diese Version ergänzt 24-Bit-RGB/Hex-Farben, Blink, farbige Tree-Verbindungen und rechteckige Matrix-Ausgabe. Die vollständige API- und Installationsreferenz ist in der englischen README dokumentiert.
