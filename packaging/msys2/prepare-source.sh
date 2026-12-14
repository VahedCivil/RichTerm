#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
version="1.0.0"
tmp="$(mktemp)"
trap 'rm -f "$tmp"' EXIT

# Keep the source archive independent of package-directory timestamps and
# PKGBUILD checksum self-reference. The PKGBUILDs remain in the release ZIP.
tar -cf - \
    --exclude='./.git' \
    --exclude='./build' \
    --exclude='./build-*' \
    --exclude='./packaging/msys2/ucrt64' \
    --exclude='./packaging/msys2/mingw64' \
    --transform='s,^[.]/,RichTerm-1.0.0/,' \
    -C "$root" . | gzip -n > "$tmp"

hash="$(sha256sum "$tmp" | awk '{print $1}')"
for environment in ucrt64 mingw64; do
    destination="$root/packaging/msys2/$environment"
    cp "$tmp" "$destination/richterm-${version}.tar.gz"
    sed -i "s/^sha256sums=.*/sha256sums=('${hash}')/" "$destination/PKGBUILD"
done

printf 'Source archive SHA-256: %s\n' "$hash"
printf 'Prepared UCRT64 and MINGW64 source archives and PKGBUILD checksums.\n'
