# Fish rendering and clock: implementation notes

Recorded on 2026-12-09. This records the local implementation and debugging work;
it is not a release announcement or a claim that all phase acceptance criteria are met.

## Changes

- Replaced the primitive demonstration scene with one autonomous procedural betta
  over black. Removed the floor, grid, extra shapes, and debug overlay from the default view.
- Added a graphics-independent simulation using seeded waypoints at a fixed 60 Hz.
  Bounded heading changes, acceleration limits, forward thrust, propulsion pulses,
  gliding, and short resting periods replace constant-speed target chasing.
- Added a nine-section body profile, small scale-like surface/color variations,
  reduced eyes, gill outlines, and a mouth stroke. The tail uses a subdivided fan;
  dorsal and anal fins attach along the body. Fin folds, lighting, pectoral flutter,
  and paired pelvic fins improve the silhouette.
- Restored the GPU ASCII pass after a temporary direct-3D view used to evaluate
  anatomy. The current grid is 256 by 120 cells over a 960 by 540 scene target.
  Original glyphs are sorted by pixel coverage, and tonal adjustment improves blue detail.
- Added a clock using system-local wall time independently of simulation time.
  It displays 12-hour ASCII digits, smaller seconds, AM/PM, and 60 minute ticks.
  No time synchronization or network dependency is introduced.

## Challenges and findings

### Window opens but scene stays black

The overlay could render while the ASCII pass remained black. Initially, successful
startup and compilation were incorrectly treated as proof of working rendering.
Changing the vertex shader and adding brightness did not establish the root cause.

Source inspection identified that raylib clears additional texture registrations
when it flushes a drawing batch. Registering the glyph atlas only in the constructor,
or registering samplers before switching shaders, did not keep those textures
available for the ASCII draw. Both scene and atlas samplers now register after
`BeginShaderMode()` on every draw. A textured fullscreen quad uses the render
texture with a vertically flipped source rectangle. The standard raylib vertex
shader is used. Actual application captures subsequently showed the fish.

### Windows exits before producing any log

The reported exit code was -1073741511 (`0xC0000139`, entry point not found), which
indicates a loader failure before application initialization. Conflicting runtime
DLLs on PATH, including those from the active Conda environment, were a likely
explanation; the specific DLL and missing symbol were not captured.

Linking libgcc and libstdc++ statically initially allowed local launches, but left
a dependency on `libwinpthread-1.dll`. The failure was subsequently reproduced by
putting Anaconda's `Library/mingw-w64/bin` first on PATH: the executable returned
`-1073741511` even for arguments that exit before window initialization. Removing
MinGW from PATH instead returned `-1073741515` (missing DLL).

GNU Windows application and test targets now use `-static` to include the MinGW
threading runtime as well. Windows system DLLs and graphics drivers remain runtime
dependencies. This change applies to MinGW builds; Linux and MSVC flags are unchanged.

Validation repeated the same Conda-first PATH that failed before the change:
the rebuilt application rendered a PNG successfully, all five Debug tests and
three Release tests passed, and argument validation also ran with MinGW removed
from PATH. PE import inspection confirmed that the rebuilt application and test
executables no longer import MinGW runtime DLLs. This verifies the reproduced
loader conflict, rather than relying on a process being visible in the agent's
desktop session.

### Geometry and swimming looked artificial

Spheres and large triangular fins produced an unconvincing shape. The first fin fans
also looked like separate petals, while uniform body stripes obscured anatomy.
Procedural body sections and attached fin ribbons now provide a more continuous
silhouette. Photographs supplied by the owner guided proportions and shading;
no photograph was copied into an asset. The result remains stylized through ASCII.

Constant-speed steering and velocity-derived instant heading changes were replaced
with progressive yaw/pitch and thrust along the body. Body-wave strength and phase
depend on speed, while fins retain independent motion during resting. The safety
envelope still clamps position; collision-aware steering and biological validation
are not complete.

### Resource lifetime and build issues

- GPU resources previously outlived `CloseWindow()`. They now leave scope before
  the OpenGL context is destroyed.
- The test target initially omitted the simulation source and failed to link;
  CMake now includes that source.
- Raylib API argument/header mismatches encountered during incremental work were
  corrected before successful builds.
- An open Windows executable prevented the linker from replacing it. The running
  instance had to be closed to finish rebuilding the clock.
- OS-level screen capture failed with an invalid handle in the execution session.
  The application capture hook instead uses raylib to save its own framebuffer.

## Verification and limits

Debug builds and the single CTest executable passed locally on Windows/MinGW.
That executable contains multiple assertions, including identical-seed determinism
and ten simulated minutes checking finite positions, bounds, heading/velocity
continuity, normalized orientation, and occurrence of movement and resting.
These assertions are Debug checks; Release defines NDEBUG and does not provide
equivalent coverage until the assertion-based harness is replaced.

Application-generated PNGs were inspected for visible ASCII output, anatomy, and
the clock. Screenshot inspection was manual, not an automated regression test.
The capture hook saves after thirty frames and exits when BETTABYTE_CAPTURE is set.
It is normally unset for continuous execution.

No measured FPS, CPU/GPU, memory, or energy results are available for this increment.
Linux, clean Windows installation, installed shader lookup, AM/PM boundary cases,
resizing at very small dimensions, and extended visual animation review remain
unverified. Shader paths currently require launching from the repository root.

## Commit preparation

### GitHub Actions follow-up

GitHub job metadata for run `48353853403` showed Linux build failing at Configure,
sanitizer failing at Configure AddressSanitizer and UndefinedBehaviorSanitizer,
and quality failing at Check formatting. Windows was cancelled by matrix fail-fast;
that run did not establish a Windows compilation failure. Public annotations only
reported exit codes, so the exact remote CMake diagnostic was not available.

Workflow inspection found that none of the Linux jobs installed raylib's graphics
and audio development dependencies. The bundled GLFW CMake code requires RandR,
Xinerama, XKB, Xcursor, XInput, and X Shape headers. All Linux jobs now install the
X11/OpenGL/ALSA development packages and Ninja explicitly on Ubuntu 24.04. Windows
uses Windows Server 2022 with an initialized MSVC environment. Matrix fail-fast is
disabled so Linux and Windows can report independently.

Formatting uses clang-format 18; analysis uses clang-tidy 18 across tracked project
translation units. C++ files were formatted and passed the same clang-format 18
dry-run locally. Sanitizer flags now cover C as well as C++, and ASan/UBSan are
configured to halt on errors. Build/test checks remain headless unit checks and do
not launch a graphics window.

After the workflow and formatting changes, the local Windows GNU Debug build,
CTest (1/1), and `git diff --check` passed. The GitHub jobs have not been rerun with
these changes, and Linux sanitizers and clang-tidy were not executed locally.
The downloaded formatter lives under the ignored build directory and is a
development tool only; no runtime dependency was added. GitHub also reports a
Node 20 deprecation warning for checkout v4; this is separate from the failed steps.

Include the source, build configuration, tests, changelog, and development notes
for this increment. Exclude `run.log` and generated preview PNGs. The previews are
covered by existing ignore rules; `run.log` is currently untracked. No commit,
release tag, or remote publication was created as part of this documentation task.
