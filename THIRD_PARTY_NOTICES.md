# Third-party notices

## raylib 5.5

BettaByte uses raylib as its native windowing and graphics abstraction. The dependency is fetched by CMake from the official raylib repository when a compatible system installation is unavailable. Consult the raylib distribution and repository license files for the exact terms included in a build.

raylib is distributed under the zlib/libpng license. Its license and copyright notice must remain available with distributed builds.

Release packaging builds the bundled library with external TTF/BDF font support
disabled. BettaByte uses the built-in bitmap font and its own ASCII glyph atlas.
This excludes the affected font-loader and atlas code associated with
[CVE-2025-15533](https://osv.dev/vulnerability/CVE-2025-15533) and
[CVE-2025-15534](https://osv.dev/vulnerability/CVE-2025-15534). The upstream version
is still 5.5; this is build-time feature removal, not a claim that upstream 5.5 is
free of advisories. A system-provided raylib build needs its own assessment.

## JSON for Modern C++ (nlohmann/json) 3.11.3

Copyright (c) 2013-2022 Niels Lohmann. Distributed under the MIT License.
Source: https://github.com/nlohmann/json/tree/v3.11.3

This header-only dependency parses and serializes local versioned settings. It
introduces no runtime network service. CMake fetches its pinned version during
configuration and installs its complete `LICENSE.MIT` alongside the notices as
`nlohmann-json-LICENSE.MIT`.
