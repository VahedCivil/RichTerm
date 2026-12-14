# Installation — RichTerm 1.0.0

RichTerm is header-only. The public CMake target is `RichTerm::RichTerm`; C++20 and the platform thread target are propagated by the package.

## CMake install/export

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
  -DRICHTERM_BUILD_TESTS=OFF -DRICHTERM_BUILD_EXAMPLES=OFF
cmake --build build --parallel
cmake --install build --prefix "$PWD/install"
```

Consumer `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.20)
project(MyApp LANGUAGES CXX)
find_package(RichTerm CONFIG REQUIRED)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE RichTerm::RichTerm)
```

Use `#include <richterm/richterm.hpp>` or `#include <RichTerm.hpp>`.

## Visual Studio CMake Projects

Open the source or consumer directory as a CMake project in Visual Studio. Set `CMAKE_PREFIX_PATH` to the install prefix when consuming an installed package. The exported target propagates C++20 and MSVC UTF-8 source decoding (`/utf-8`). Alternatively, use `find_package` from the consumer CMake project as shown above.

## Visual Studio Native C++ / NuGet

The package layout is under `packaging/visual-studio/`. Build with NuGet CLI:

```powershell
nuget pack .\packaging\visual-studio\RichTerm.nuspec -OutputDirectory .\artifacts
```

Add the resulting `RichTerm.1.0.0.nupkg` to the project's NuGet sources and install it. The package `.props` adds `include`, selects C++20, and sets `/utf-8`. A real MSVC restore/build is required before describing this path as validated.

## MSYS2 UCRT64 and MINGW64

Use the PKGBUILD that matches the active shell under `packaging/msys2/ucrt64/` or `packaging/msys2/mingw64/`. Run `./packaging/msys2/prepare-source.sh` from the repository root to create the local source archives beside the PKGBUILDs and update their SHA-256 values. Then use the matching shell and `makepkg --syncdeps --cleanbuild`. See `packaging/msys2/README.md`. These are local package build instructions, not an official MSYS2 repository listing.

## Tests

The project CMake options are:

- `RICHTERM_BUILD_TESTS` — build the regression test executable.
- `RICHTERM_BUILD_EXAMPLES` — build all standalone examples.
- `RICHTERM_ENABLE_WARNINGS` — enable project warning flags for tests and examples.

After installing, configure and build `tests/consumer` with `CMAKE_PREFIX_PATH` set to the installation prefix. CI runs this consumer test on its supported OS matrix.
