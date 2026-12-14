# RichTerm 1.0.0 — MSYS2 packages

Separate PKGBUILDs are provided for UCRT64 and MINGW64. The package name is derived from `MINGW_PACKAGE_PREFIX`, so the same PKGBUILD pattern produces the environment-specific package name.

- `ucrt64/PKGBUILD`: run in an MSYS2 UCRT64 shell.
- `mingw64/PKGBUILD`: run in an MSYS2 MINGW64 shell.

From the repository root, run `./packaging/msys2/prepare-source.sh`. It creates the matching local source archive beside both PKGBUILDs and writes the exact SHA-256 into each file. Then open the matching MSYS2 shell, change to its package directory, and run:

```bash
cd packaging/msys2/ucrt64   # in UCRT64 shell; use mingw64 in MINGW64 shell
makepkg --syncdeps --cleanbuild
```

The package is architecture/environment-specific and installs headers plus the CMake package under the active `${MINGW_PREFIX}`. There are no runtime third-party dependencies. The PKGBUILD includes a test phase. The archive and checksum must be generated from the exact final release source.

**Validation status:** PKGBUILD syntax and package build have not been tested with MSYS2/makepkg in this Linux environment. The packages are prepared for local build, not published in the official MSYS2 repository. Public installation requires a GitHub Release download or upstream MSYS2 repository acceptance; users cannot install it from the official repository until that happens.
