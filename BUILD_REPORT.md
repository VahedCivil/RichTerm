# RichTerm 0.4.0 — Build and regression report

## Implemented in this source package

- Added `Console::SetColor()` and `Console::SetTheme()` with OneDarkPro, MaterialDesignDark and MaterialDesignLight presets plus user-defined theme role styles.
- Added unambiguous BBCode aliases (`b` = bold, `bl` = blue, `k` = black, plus basic color/style aliases).
- Extended Progress with configurable description width/alignment, elapsed/remaining time visibility, `{h}`/`{m}`/`{s}` time formatting, custom file information and average file transfer speed.
- Changed live single-line rendering to write the replacement before erasing trailing characters rather than clearing the whole line before every update.
- Reworked the standalone examples and added a comprehensive multi-feature showcase.
- Added GIF/screenshot directories and updated English/Farsi documentation, API reference, changelog and version metadata.

## Validation performed in this environment

| Validation | Result |
|---|---|
| GCC 14.2 Debug build, all examples and tests | PASS |
| GCC 14.2 Release build with `-Werror` | PASS |
| Clang 17 Release build with `-Werror` | PASS |
| CTest regression suite (GCC Debug/Release, Clang Release, ASan/UBSan) | PASS (1/1 each) |
| AddressSanitizer + UndefinedBehaviorSanitizer build and CTest | PASS (1/1) |
| Smoke-run of all nine example executables with redirected output | PASS |
| Final ZIP extracted and rebuilt with GCC Release + `-Werror`, then CTest | PASS (1/1) |
| CMake install and separate `find_package(RichTerm 0.4.0)` consumer build | PASS |
| Windows/MSVC and macOS builds | Not run |
| Interactive terminal visual inspection | Not run |

The tests and examples were built locally from the extracted source tree. No GitHub Actions run or remote repository update was performed.

## Known limitations and items requiring manual validation

- Console serializes individual writes, but Progress's multi-line cursor region and Status's single-line cursor region are not multiplexed into one coordinated live layout. Do not run both live renderers concurrently on the same terminal until a shared live-layout manager is implemented.
- Theme semantic roles are exposed for application code to apply. Arbitrary text is not automatically classified into numbers, dates, arrays, times or programming-language tokens.
- File transfer speed is an average measured since the Progress object was constructed, not a smoothed instantaneous rate.
- Unicode width support handles common combining marks, East Asian wide characters and emoji sequences, but is not a complete generated Unicode grapheme implementation.
- Windows UTF-8/VT code requires real Windows/MSVC and terminal verification.
- No GIF is included: capture the showcase on the target terminal and save it as `docs/gifs/richterm-showcase.gif`.
