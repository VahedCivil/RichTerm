# RichTerm 0.5.0 — Build and regression report

## Changes

- Fixed markup parsing across automatic format-argument boundaries by rendering unstyled format segments as one markup document.
- Added regression tests for yellow date text, cyan integer formatting, green percentage formatting, and removal of stray `[/]` text.
- Removed Theme presets and the `SetTheme` API; retained `SetColor`, BBCode and explicit style tokens.
- Reduced default Progress refresh from 12 FPS to 6 FPS and Status refresh from 10 FPS to 5 FPS.
- Added Tree, Columns, Layout and Logger public headers and examples.
- Added localized README landing pages for Persian, Sorani Kurdish, Kurmanji Kurdish, German, Simplified Chinese, Japanese and Russian under `docs/translations/`.
- Hardened format width/precision parsing against integer overflow and documented the supported format subset.

## Validation performed

- GCC 14.2 Release build: PASS (all tests and all examples).
- CTest Release: PASS (1/1).
- GCC 14.2 AddressSanitizer + UndefinedBehaviorSanitizer Debug build: PASS.
- CTest with ASan/UBSan and leak detection: PASS (1/1).
- CMake install: PASS.
- Separate consumer using `find_package(RichTerm 0.5.0 CONFIG REQUIRED)`: PASS.
- Interactive pseudo-terminal output check for `datetime`, `formatting`, `tree`, `columns_layout` and `logging`: PASS; ANSI colors and expected text were present.

Windows/MSVC visual behavior was not run in this Linux environment; use the included GitHub Actions matrix and a real Windows terminal before claiming Windows visual compatibility.

## External reference limitation

The ColormaCpp README could not be retrieved in this session (the repository connector and public page fetch both failed). Therefore, the format engine was compared against RichTerm's existing `docs/FORMAT_SPECIFIERS.md`, implementation and regression tests; complete feature-by-feature parity with ColormaCpp is **not claimed**. The exact upstream reference should be rechecked before claiming full compatibility.
