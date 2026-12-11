# Changelog

- Hardened configuration nesting and reads, rejected reserved device profile names,
  and removed unused external font loaders from bundled release builds after advisory review.

- Added a continuous extended aquarium across monitors, with a saved Display toggle, F11, and `--span`.

- Added monitor selection, independent named profiles, and a Windows multi-monitor launcher.
- Added independent screen saver windows across monitors with supervised shutdown.

- Added supplied BettaByte branding to Windows executables, window icons, and installers.
- Added a borderless `--wallpaper` mode and a dedicated Lively import archive.

## [Unreleased]

- Built the Windows application and SCR with the GUI subsystem so Start menu
  launches do not open a console window; command-line arguments remain supported.

- Added portable Windows ZIP/NSIS packaging, executable-relative resources,
  screensaver launch/configuration/preview modes, and a manual package workflow.
- Added a Code of Conduct, security reporting policy, and structured GitHub bug
  and feature request forms.

- Standardized menus, controls, clock style names, status messages, screenshot
  notices and user documentation on English; refreshed native application captures.

- Increased body/tail curvature during turns and vertical exploration; added a
  saved Mystery mode with four to seven rapid yaw turns and two to four barrel
  rolls per stop, followed by travel to another random location.
- Fixed plant size changing with fish variety, size or Mystery framing by
  compensating the complete 3D plant geometry for camera distance.
- Added eight reference-driven procedural water plant forms, per-instance placement
  controls, leaf sway, validated persistence, presets, and ASCII plant captures.

- Added Terminal relief and Pixel ASCII clock faces, optional dates on every face,
  clock presets, persisted controls, and responsive bounds for all six styles.
- Added effort-driven tail beats, delayed fin waves, turn bending and subtle banking,
  wider destinations, earlier turns, and sustained cruising through transitions.

- Statically linked the MinGW threading runtime on Windows to prevent silent
  startup failures caused by Conda's incompatible `libwinpthread-1.dll`.

- Added configurable screen roaming, longer crossings, diagonal exploration, and
  fewer arrival pauses while preserving bounded turns and acceleration.
- Added F12 PNG captures, seeded diagnostic captures at a chosen simulation time,
  and a reproducible gallery refresh script with image hashes and source metadata.

- Added adjustable translucent menus and kept the color picker inside the panel
  so the swimming area remains visible during color changes.
- Added configurable vertical exploration, alternate height-band destinations,
  arrival slowing, angular acceleration, and upright rest recovery. Adapted wall
  margins and view envelopes to preserve room for climbs and descents.

- Added reference-driven Halfmoon, Crowntail, Plakat, Doubletail, Veiltail,
  Elephant Ear, Alien, and Giant Plakat procedural forms with an optional
  elephant-ear modifier, live variety selection, and form-aware framing.
- Added 17 common-color palettes, spatial pigment patterns, accent-color controls,
  metallic highlights, JSON examples, persistence, and appearance/render tests.

- Replaced RGB color sliders with a shared visual HSV square and hue strip for
  fish, ASCII, clock, and background colors, with swatches, hex display, and cancel.

- Added selectable digital ASCII, compact, seven-segment, and analog ASCII clock
  styles, with live preview, persistence, and style-specific layout bounds.

- Added a live native settings panel for fish, swimming, ASCII, clock, and display
  controls, with Save/Cancel/Restore and JSON import/export.
- Added validated user-local settings, a versioned schema, six style presets, and
  explicit configuration/preset launch arguments using nlohmann/json 3.11.3.
- Reduced default fish size to 75%, expanded camera-aware swimming bounds, reserved
  optional clock space, and varied cruising speeds, waypoint distances, and rests.
- Added configuration recovery/persistence tests and an optional graphics interaction
  test; enabled simulation assertions in Release builds.

- Prepared main-branch protection and squash-merge settings with a guarded GitHub
  CLI activation script; activation requires authenticated repository administration.
- Added contribution/PR guidelines, CODEOWNERS, GitHub Actions dependency updates,
  EditorConfig, and CI permissions, immutable action pins, concurrency, and timeouts.

- Established the Phase 0 native C++20/raylib foundation.
- Added the Phase 1 off-screen 3D scene and GPU ASCII post-processing renderer.
- Added a single autonomous betta with seeded waypoint swimming, fixed-timestep updates,
  gradual turns, propulsion pulses, gliding, and resting periods.
- Added original procedural body geometry, scale-like surface variation, eyes, gill
  outlines, mouth detail, and independently animated caudal, dorsal, anal, pectoral,
  and pelvic fins.
- Refined the fish-only ASCII presentation with coverage-sorted glyphs and improved
  blue detail against a black background.
- Added a local-time ASCII clock with 12-hour digits, seconds, AM/PM, and minute ticks.
- Fixed ASCII sampler registration across raylib render batches and released GPU
  resources before closing the window.
- Statically linked GCC and C++ runtimes for Windows GNU builds to reduce DLL conflicts.
- Extended simulation checks for determinism, containment, smooth motion, and resting.
- Added explicit Linux graphics/audio development packages and Windows MSVC setup
  to CI, pinned formatting/analysis tools to version 18, and formatted C++ sources.
- Disabled build matrix fail-fast and expanded sanitizer instrumentation to C sources.
