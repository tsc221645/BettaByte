# BettaByte

BettaByte is a native C++20/raylib real-time 3D aquarium project with a GPU-first ASCII presentation pipeline.

## Phase 0 status

The repository currently contains the project foundation: architecture and requirements documentation, a minimal native window, CMake presets, a smoke test, a starter preset, and CI configuration. The ASCII renderer, fish simulation, and aquarium content are intentionally deferred to later phases.

## Build

Requirements: CMake 3.25+, a C++20 compiler, Ninja, and an internet connection on the first configure when raylib is not installed locally. CMake fetches raylib 5.5 and records it in the build directory; no runtime network access is required.

```text
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

To use a system raylib installation, configure with `-DBETTABYTE_FETCH_RAYLIB=OFF`.

## Scope

See [the project specification](docs/specifications/project-specification.md) and [the roadmap](docs/specifications/development-roadmap.md). Phase 0 must be reviewed before Phase 1 begins.
