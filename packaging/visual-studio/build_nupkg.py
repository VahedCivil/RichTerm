#!/usr/bin/env python3
"""Create a NuGet v2-style nupkg from the current RichTerm source tree.

Prefer `nuget pack RichTerm.nuspec` on Windows when the NuGet CLI is available.
This standard-library fallback keeps the package artifact reproducible in a
minimal build environment; it does not replace an MSVC restore/build test.
"""
from pathlib import Path
from uuid import NAMESPACE_URL, uuid5
from zipfile import ZIP_DEFLATED, ZipFile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
OUTPUT = HERE / "artifacts" / "RichTerm.1.0.0.nupkg"
PACKAGE_GUID = str(uuid5(NAMESPACE_URL, "https://github.com/VahedCivil/RichTerm/releases/tag/v1.0.0"))

CONTENT_TYPES = """<?xml version="1.0" encoding="utf-8"?>
<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">
  <Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml" />
  <Default Extension="psmdcp" ContentType="application/vnd.openxmlformats-package.core-properties+xml" />
  <Default Extension="nuspec" ContentType="application/octet" />
  <Default Extension="hpp" ContentType="application/octet" />
  <Default Extension="props" ContentType="application/octet" />
  <Default Extension="md" ContentType="application/octet" />
</Types>"""

rels = f"""<?xml version="1.0" encoding="utf-8"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
  <Relationship Type="http://schemas.openxmlformats.org/package/2006/relationships/metadata/core-properties"
    Target="package/services/metadata/core-properties/{PACKAGE_GUID}.psmdcp" Id="R{PACKAGE_GUID.replace('-', '')}" />
</Relationships>"""

core_properties = """<?xml version="1.0" encoding="utf-8"?>
<coreProperties xmlns="http://schemas.openxmlformats.org/package/2006/metadata/core-properties"
  xmlns:dc="http://purl.org/dc/elements/1.1/">
  <dc:creator>VahedCivil</dc:creator>
  <dc:description>Header-only C++20 terminal presentation library.</dc:description>
  <dc:identifier>RichTerm</dc:identifier>
  <version>1.0.0</version>
</coreProperties>"""

OUTPUT.parent.mkdir(parents=True, exist_ok=True)
with ZipFile(OUTPUT, "w", ZIP_DEFLATED) as package:
    package.write(HERE / "RichTerm.nuspec", "RichTerm.nuspec")
    package.write(HERE / "build" / "native" / "RichTerm.props", "build/native/RichTerm.props")
    package.write(ROOT / "LICENSE", "LICENSE")
    for header in sorted((ROOT / "include").rglob("*")):
        if header.is_file():
            package.write(header, str(Path("include") / header.relative_to(ROOT / "include")))
    package.writestr("[Content_Types].xml", CONTENT_TYPES)
    package.writestr("_rels/.rels", rels)
    package.writestr(
        f"package/services/metadata/core-properties/{PACKAGE_GUID}.psmdcp",
        core_properties,
    )

print(f"Created {OUTPUT} ({OUTPUT.stat().st_size} bytes)")
