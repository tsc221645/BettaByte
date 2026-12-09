# Development workflow

1. Read the relevant specification and architecture document.
2. Make the smallest phase-scoped change.
3. Format C++ with clang-format and inspect compiler warnings.
4. Configure and build with the CMake preset.
5. Run CTest; use sanitizers where supported.
6. Record limitations and measured results in documentation.
   For visible changes, run `scripts/capture-gallery.ps1`, inspect its images,
   and include the relevant updates from `docs/gallery/` with the change.
7. Request owner review at the phase boundary.

Do not publish releases, create tags, or claim unsupported platform integrations without explicit approval and evidence.
