# GitHub publication checklist — RichTerm 1.0.0

This checklist describes publication steps. Building the source archive does not push commits, create a tag, or publish a GitHub Release.

## Source and version integrity

- [ ] Confirm the source archive was built from the intended clean Git commit and branch.
- [ ] Confirm `CMakeLists.txt`, `include/richterm/richterm.hpp`, `CITATION.cff`, README, changelog and package metadata all identify `1.0.0`.
- [ ] Review the complete diff and verify no build artifacts or unrelated files are included.
- [ ] Confirm the MIT license and all package metadata.

## Build and test

- [ ] Configure, build and run CTest in Debug and Release.
- [ ] Build every example.
- [ ] Install to a prefix containing spaces and build `tests/consumer` using `find_package(RichTerm CONFIG REQUIRED)`.
- [ ] Run GCC, Clang, MSVC and AppleClang CI jobs.
- [ ] Run AddressSanitizer and UndefinedBehaviorSanitizer jobs.
- [ ] Build and test the UCRT64 and MINGW64 packages in their matching MSYS2 shells.
- [ ] Restore/build the NuGet package in a real MSVC Native C++ project.
- [ ] Manually test cursor behavior, RGB, Blink, Unicode and redirected output in Windows Terminal, Linux terminal and macOS Terminal/iTerm-compatible terminal.

## Media and documentation

- [ ] Capture `docs/gifs/showcase.gif`, `docs/gifs/progress.gif` and `docs/gifs/status.gif` from the final source.
- [ ] Capture the PNGs listed in `docs/screenshots/README.md`.
- [ ] Verify every README media path exists and images are readable at their configured widths.
- [ ] Review translations; non-English translations must be reviewed by a competent speaker before claiming parity.

## GitHub publication

- [ ] Push the reviewed source to `main`.
- [ ] Wait for every required GitHub Actions job to pass.
- [ ] Create the annotated tag only after explicit maintainer approval:

  ```bash
  git tag -a v1.0.0 -m "RichTerm 1.0.0"
  git push origin v1.0.0
  ```

- [ ] Create the GitHub Release for `v1.0.0` and attach the final source ZIP and verified package artifacts.
- [ ] Do not describe MSYS2 or NuGet packages as tested until their native validation steps above have passed.
- [ ] Confirm the GitHub Release page, checksums and installation instructions.
