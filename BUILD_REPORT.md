# RichTerm 1.0.0 — Local build and validation report

This report records commands actually run in the Linux build environment for the 1.0.0 source tree. It does not imply that GitHub Actions, Windows/MSVC, macOS/AppleClang, MSYS2, or a physical terminal emulator has been tested.

## Environment

- OS: Linux (container environment)
- GCC: 14.2.0
- Clang: 17.0.0
- CMake: 3.31.6
- Language standard: C++20

## Results

| Validation | Result | Notes |
|---|---|---|
| GCC Debug configure/build | PASS | Tests and all 13 examples built |
| GCC Debug CTest | PASS | `richterm_tests`: 1/1 |
| GCC Release configure/build | PASS | Tests and all 13 examples built |
| GCC Release CTest | PASS | `richterm_tests`: 1/1 |
| Clang Release configure/build | PASS | Tests and all 13 examples built |
| Clang Release CTest | PASS | `richterm_tests`: 1/1 |
| ASan + UBSan regression test | PASS | `richterm_tests`: 1/1; leak detection and halt-on-UB enabled |
| CMake install | PASS | Prefix path contained spaces: `/tmp/RichTerm install prefix` |
| Independent CMake consumer | PASS | `find_package(RichTerm CONFIG REQUIRED)`, public target and runtime check |
| Runtime examples | PASS | All 13 GCC Release examples executed with exit code 0 and empty stderr |
| NuGet archive integrity | PASS | ZIP integrity checked; package structure inspected |
| MSYS2 UCRT64/MINGW64 makepkg | NOT RUN | MSYS2 toolchains and makepkg are unavailable in this environment |
| NuGet restore + MSVC Native C++ build | NOT RUN | Windows/MSVC and NuGet CLI are unavailable |
| Windows/MSVC CI | NOT RUN | Requires GitHub Actions run or native Windows machine |
| macOS/AppleClang CI | NOT RUN | Requires macOS runner |
| Physical terminal Cursor/True Color/Blink checks | NOT RUN | No interactive Windows Terminal/macOS/Linux emulator validation |

## Important implementation limits

- `Progress` keeps a multi-line frame anchored at its first row, clips live lines to avoid terminal wrapping, and moves below the final frame on stop. This was validated through ANSI/Unicode output tests, not a physical cursor test.
- `Progress` and `Status` do not share a live-region manager. Do not run both concurrently on the same terminal. Logger output is not multiplexed with an active live frame.
- RGB emits 24-bit ANSI SGR; RichTerm does not probe True Color support. Alpha blending is not supported.
- `Blink` is terminal-dependent.
- `Columns` preserves explicit newlines and strips ANSI CSI sequences for width measurement, but does not wrap or truncate long cells.
- `Matrix` accepts rectangular `std::vector<std::vector<std::string>>` input; ragged rows throw `std::invalid_argument`.
- The NuGet package has not been restored or built by MSVC. The MSYS2 PKGBUILDs have not been run by `makepkg`.
- README media paths are prepared, but the final 1.0.0 GIF/PNG recordings must be captured and added by the maintainer.

## Reproduction commands

```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug \
  -DRICHTERM_BUILD_TESTS=ON -DRICHTERM_BUILD_EXAMPLES=ON
cmake --build build-debug --parallel
ctest --test-dir build-debug --output-on-failure

cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release \
  -DRICHTERM_BUILD_TESTS=ON -DRICHTERM_BUILD_EXAMPLES=ON
cmake --build build-release --parallel
ctest --test-dir build-release --output-on-failure
```

The full GitHub Actions workflow is defined in `.github/workflows/ci.yml`; its remote results must be checked after pushing the source.
