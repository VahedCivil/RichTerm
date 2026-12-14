# API Reference (1.0.0)

## Headers

| Header | Main API |
|---|---|
| `<richterm/console.hpp>` | `Console`, `ConsoleOptions`, terminal and live-output helpers |
| `<richterm/format.hpp>` | `format`, `format_error`, `format_segments` |
| `<richterm/style.hpp>` | `Color`, `RGBColor`, `Style`, `ColorMode`, `TextStyle`, `rgb`, `parse_hex_color`, `on`, `colorize` |
| `<richterm/table.hpp>` | `Table`, `TableColumn`, `Alignment` |
| `<richterm/tree.hpp>` | `Tree` with independently configurable guide color |
| `<richterm/matrix.hpp>` | `Matrix`, rectangular string matrix rendered through `Table` |
| `<richterm/columns.hpp>` | `Columns` |
| `<richterm/layout.hpp>` | `Layout` |
| `<richterm/logging.hpp>` | `Logger`, `LogLevel` |
| `<richterm/panel.hpp>` | `Panel` |
| `<richterm/datetime.hpp>` | `format_datetime`, `format_date`, `format_time`, `format_duration` |
| `<richterm/unicode.hpp>` | UTF-8 and terminal-cell width helpers (implementation support) |
| `<richterm/progress.hpp>` | `Progress`, `ProgressTask`, `TaskId` |
| `<richterm/status.hpp>` | `Status` |
| `<richterm/richterm.hpp>` | All public headers and version macros |

## Console

- `Console(std::ostream&, ConsoleOptions)` binds output to a stream.
- `print(text)` renders markup and appends a newline.
- `print(format_string, args...)` formats arguments and appends a newline.
- `write(...)` is the no-newline equivalent.
- `print(const Table&)` writes a table.
- `print(const Matrix&)` writes a matrix through the Table renderer.
- `rule(title)` prints a horizontal rule.
- `pause(seconds)` or `pause(std::chrono::duration)` pauses execution.
- `clear()` clears an interactive terminal and does nothing for redirected streams.
- `is_terminal()` and `supports_live_output()` expose terminal detection.
- `render_markup(text, base_style)` returns rendered text without adding a newline.
- `SetColor(foreground, background)` sets the default style for untagged output.

On Windows, a real console output handle is initialized for UTF-8 and Virtual Terminal processing. CMake consumers using MSVC inherit `/utf-8`. This fixes box-drawing and spinner glyphs when the active terminal font supports them.

## Format engine

`richterm::format("{:.3f}", value)` returns a string. Replacement fields are automatic and consume arguments left-to-right. A field is `{}` or `{:spec}`. Positional and named fields are not available. See [FORMAT_SPECIFIERS.md](FORMAT_SPECIFIERS.md).

## Colors and styles

`RGBColor` stores three 8-bit channels. Use `rgb(red, green, blue)` to construct a color; each channel is checked and values outside `[0, 255]` throw `std::out_of_range`. `parse_hex_color("#RRGGBB")` returns `std::optional<RGBColor>` and rejects all other lengths or non-hex characters. `on(RGBColor)` selects an RGB background. `Style::blink` emits SGR 5; support is terminal-dependent. Markup accepts `[blink]...[/]`, `[#RRGGBB]...[/]`, and `[foreground on #RRGGBB]...[/]`.

ANSI RGB uses SGR `38;2;r;g;b` for foreground and `48;2;r;g;b` for background. Alpha is not supported. RichTerm does not currently probe True Color capability; terminal compatibility depends on the terminal emulator and `ColorMode` selection.

## Tables

`Table::add_column(header, alignment, min_width)` defines a column. `add_row(...)` appends a row and validates the number of cells. `render()` returns markup-capable text. `Console::print(table)` writes it to the configured stream.

## Progress

```cpp
richterm::Progress progress(console, 28, true, 6.0); // bar width, auto refresh, FPS
auto task = progress.add_task("Compile", 100.0);
progress.start();
progress.update(task, 30.0);
progress.advance(task, 5.0);
progress.stop();
```

On a recognized terminal, `start()` launches a small refresh thread and redraws the task frame in place. Task changes are synchronized; `tasks()` returns a snapshot copy. `stop()` joins the worker, leaves the final frame visible and moves the cursor below it. Live frame lines are clipped to the configured/current terminal width minus one cell to avoid automatic wrapping; ordinary Console output is not clipped. `auto_refresh=false` disables the worker. When output is redirected, Progress prints an initial snapshot at `start()`, a final snapshot at `stop()`, and intermediate snapshots on explicit `refresh()` calls. It never emits cursor-control sequences in this mode.

Use `set_bar_width()` and `set_description_width()` and `set_description_alignment()` to configure the description column. `set_show_elapsed()` and `set_show_remaining()` control timing columns. `set_time_format()` accepts `{h}`, `{m}` and `{s}` tokens. `set_file_progress(completed_bytes, total_bytes)` adds file sizes and average transfer speed; `set_file_info()` sets a custom information line. The average speed is measured from Progress construction time.

The default refresh rate is 6 FPS; custom rates must be finite and within `(0, 1000]` frames per second. Totals and completion values must be finite and non-negative. A zero total is displayed as complete.

## Status

```cpp
richterm::Status status(console, "Compiling", 5.0);
status.start();
status.update("Running tests");
status.stop("All checks passed");
```

Status displays an animated Unicode spinner on interactive terminals. Single-line refreshes now write the new frame before erasing trailing characters rather than clearing the entire line first. On redirected streams it emits ordinary log lines. The default refresh rate is 5 FPS; custom rates must be finite and within `(0, 1000]`. Console serializes individual writes, but concurrent multi-line Progress and single-line Status cursor regions are not a fully multiplexed live layout; avoid running both renderers simultaneously on the same terminal until a shared live-layout manager is introduced.

## Threading and lifetime

Progress and Status own their worker threads and join them in `stop()` and their destructors. Destroy these objects before the referenced `Console`; the Console and its output stream must outlive active renderers. Avoid destroying a renderer from its own worker callback. Console serializes writes made through its API.

## Error behavior

Malformed format strings, incompatible types, missing/extra arguments, invalid specs, table row-size mismatches and invalid progress values throw standard exceptions (`format_error`, `invalid_argument`, or `out_of_range`).


## Markup extensions

- `[/]` closes the most recently opened markup tag.
- `Console::escape_markup(text)` escapes square brackets so input is printed literally.

## Console helpers

- `pause(double seconds)` pauses for a finite, non-negative number of seconds.
- `pause(std::chrono::duration)` accepts a standard chrono duration.
- `clear()` clears and homes an interactive terminal; redirected streams are unchanged.

## Table wrapping and line styles

- `set_max_width(width)` constrains the table width and wraps cell contents when needed.
- `set_line_style(style)` selects the markup style for row separator lines independently of the outer border style.

## Panel

`Panel(content, title)` creates a bordered content block. Use `set_width`, `set_padding`, `set_alignment`, `set_border_style`, `set_title_style`, and `set_content_style` to customize it. `render()` returns markup-capable text, and `Console::print(panel)` writes it.

## Date and time

- `format_datetime(system_clock::time_point, pattern)` formats a timestamp using `std::put_time` directives.
- `format_date(...)` and `format_time(...)` provide date-only and time-only defaults.
- `format_duration(std::chrono::duration)` formats elapsed durations as `hours:minutes:seconds` (or `minutes:seconds`).

## Progress colors

- `set_bar_color(Color)` changes the completed portion of determinate bars.
- `set_pulse_color(Color)` changes the indeterminate pulse glyph.

## BBCode aliases

`b` is bold, `i` italic, `u` underline, `r` red, `g` green, `y` yellow, `bl` blue, `k` black, `m` magenta, `c` cyan and `w` white. The `bl` alias is deliberately distinct from `b` (bold) and `k` (black).



## Tree, Columns, Matrix and Layout

`Tree::add(label)` adds a child and returns it for nested construction. `set_guide_color(Color)` or `set_guide_color(RGBColor)` styles the connector glyphs; node labels remain independent. `Tree::render()` returns markup-capable Unicode branch text. `Columns::add(text)` appends an item; `render(width)` arranges items in a row-major grid, preserves explicit multiline cells and strips ANSI escapes for width measurement. Long items are not wrapped or truncated. `Layout::add_row(cells)` adds an aligned row of columns and `render()` returns all rows. `Matrix` accepts `std::vector<std::vector<std::string>>`; all rows must have equal lengths. Ragged matrices throw `std::invalid_argument`, and empty matrices render empty output.

## Logging

`Logger logger(console, name)` writes timestamped records. Set the minimum severity with `set_level(LogLevel::debug)`; available methods are `trace`, `debug`, `info`, `warning`, `error`, and `critical`. Logging is serialized per Logger instance.

See [LIVE_RENDERING.md](LIVE_RENDERING.md) for refresh behavior and lifecycle constraints, and [RICH_INSPIRED_EXAMPLES.md](RICH_INSPIRED_EXAMPLES.md) for selected example mappings.
