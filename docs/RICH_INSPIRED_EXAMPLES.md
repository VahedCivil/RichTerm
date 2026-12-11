# Rich-inspired C++ examples

These examples reproduce selected terminal presentation patterns commonly demonstrated by Python Rich, using RichTerm's own C++20 API rather than attempting a source-level port.

| Pattern | RichTerm example | Main API |
|---|---|---|
| Styled formatting | `examples/formatting.cpp` | `Console`, format strings, BBCode |
| Date and time | `examples/datetime.cpp` | `format_date`, `format_time`, `format_duration` |
| Nested tree | `examples/tree.cpp` | `Tree` |
| Multi-column content | `examples/columns_layout.cpp` | `Columns`, `Layout` |
| Structured log messages | `examples/logging.cpp` | `Logger`, `LogLevel` |
| Progress and status | `examples/progress.cpp`, `examples/status.cpp` | `Progress`, `Status` |

Build every example with the standard CMake workflow in the main README. The output is terminal-dependent: automatic color is suppressed for redirected streams, while the visual animation is enabled only on an interactive terminal.
