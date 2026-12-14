# RichTerm 1.0.0 — Visual Studio Native C++ NuGet package

The package contains the public headers and an MSBuild `.props` file that adds the package `include` directory, selects C++20, and enables UTF-8 source decoding for MSVC.

## Package artifact

A `RichTerm.1.0.0.nupkg` artifact is included under `artifacts/`. It is a ZIP-based NuGet package layout with headers, MSBuild props and package metadata. Its ZIP integrity has been checked, but it has not been restored by NuGet or built by MSVC in this environment.

## Rebuild the package

Run from this directory in PowerShell with NuGet CLI installed:

```powershell
nuget pack .\RichTerm.nuspec -OutputDirectory .\artifacts
```

The resulting package is `RichTerm.1.0.0.nupkg`. The standard-library fallback can be rebuilt with `python build_nupkg.py` when NuGet CLI is unavailable; use NuGet CLI on Windows for the canonical package generation.

## Consume in a Native C++ project

1. Add the `RichTerm` package (version `1.0.0`) through NuGet Package Manager.
2. Include the public header:

```cpp
#include <richterm/richterm.hpp>
```

3. Build with a Visual Studio toolset supporting C++20.

The package is header-only and has no third-party runtime dependencies. This packaging layout has been inspected as a NuGet/MSBuild package, but **a real MSVC/NuGet restore-and-build test has not been run in this Linux environment**. Do not claim MSVC validation until the Windows CI/consumer test succeeds.

For Visual Studio CMake Projects, prefer the exported CMake package and `RichTerm::RichTerm` target; NuGet is provided for traditional MSBuild Native C++ projects.
