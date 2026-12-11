# BettaByte

<img src="Bettabyte.png" width="160" alt="BettaByte logo">

BettaByte is a native, offline desktop aquarium simulation built around a real-time 3D scene and a GPU-first ASCII presentation pipeline. The project targets Windows and Linux and is designed to remain lightweight enough for continuous background use.

[![BettaByte ASCII aquarium](docs/gallery/aquarium.png)](docs/gallery/README.md)

See the [project gallery](docs/gallery/README.md) for swimming, varieties, colors,
clock styles, and settings screenshots. Press F12 in the application to save a capture.

## Features

- Native C++20 application using raylib and OpenGL 3.3.
- Windows application and installer icons, plus a dedicated [Lively wallpaper mode](docs/development/wallpaper.md).
- [Monitor selection and independent aquarium profiles](docs/development/multi-monitor.md), with a Windows launcher and multi-monitor screen saver.
- Optional continuous aquarium across the desktop, with a fish that swims between monitors (`--span` or F11).
- Real-time 3D rendering through an off-screen framebuffer.
- GLSL ASCII post-processing with a runtime-generated glyph atlas.
- Luminance-based glyph selection using the traditional ` .:-=+*#%@` character set.
- Configurable internal render resolution and character-grid dimensions.
- Local JSON presets and offline operation.
- Eight procedural aquatic plant forms with placement, size, depth, and sway controls.
- Optional Mystery mode with rapid spins and barrel rolls at randomly selected stops.
- Six clock faces, including beveled terminal and pixel ASCII styles, with
  configurable seconds, AM/PM, and an optional local date.
- Architecture prepared for autonomous Betta splendens simulation, procedural environments, and platform integrations.

## Technology

- C++20
- raylib 5.5
- OpenGL 3.3 Core
- GLSL
- CMake
- JSON configuration

## Requirements

- CMake 3.25 or newer.
- A compiler with C++20 support.
- Ninja when using the included CMake presets.
- Internet access during the first configure if raylib is not installed locally. The application itself does not require network access.

## Build

From the repository root:

```powershell
cmake --preset debug
cmake --build --preset debug
```

For a release build:

```powershell
cmake --preset release
cmake --build --preset release
```

To use a compatible system raylib installation instead of fetching raylib:

```powershell
cmake --preset debug -DBETTABYTE_FETCH_RAYLIB=OFF
```

## Run

Run the executable from the repository root, or open it directly from its packaged
folder. Shaders and built-in presets are located relative to the executable:

```powershell
.\build\debug\bettabyte.exe
```

The application opens a native window. Close the window using the normal platform close control.

## Test

```powershell
ctest --preset debug
```

The test suite currently contains lightweight unit tests and will grow with the simulation, configuration, and rendering systems.

## Configuration

To install the animated desktop wallpaper, follow the [Lively installation guide](docs/development/wallpaper.md).
Use Lively's free GitHub installer edition; the Store/MSIX edition cannot import BettaByte.
The guide covers import, spanning monitors, settings, updates, and the MSIX error.

For portable packages, installers, and Windows screen saver modes, see the
[distribution guide](docs/development/distribution.md).

The application interface is in English.

Community participation follows the [Code of Conduct](CODE_OF_CONDUCT.md).
Report vulnerabilities using the [security policy](SECURITY.md); use GitHub's
issue forms for ordinary bugs and feature requests.

Press **Esc** to open the settings panel. Preview fish colors, size, swimming,
ASCII rendering, clock appearance, and display settings immediately. **Save**
saves changes; **Cancel** or Esc restores the settings from when the panel opened.

The Fish tab includes eight selectable betta forms, an optional elephant-ear fin
modifier, and 17 common-color palettes. Variety and color are independent; the
visual picker also lets you customize body, fins, and accent colors. See
[betta varieties and colors](docs/development/betta-varieties.md) for the reference
mapping, patterns, and JSON examples.

Settings use versioned JSON in `%APPDATA%\BettaByte\settings.json` on Windows or
`$XDG_CONFIG_HOME/bettabyte/settings.json` (otherwise `~/.config/bettabyte/settings.json`)
on Linux. No file is written until you save. Presets are in [`presets/`](presets/).

```powershell
.\build\debug\bettabyte.exe --preset crimson
.\build\debug\bettabyte.exe --config path\settings.json
```

See [configuration and controls](docs/development/configuration.md) for import/export,
validation behavior, and testing instructions.

## Repository layout

```text
src/       Native application and rendering code
shaders/   GLSL shaders
presets/   JSON aquarium presets
tests/     Unit and integration tests
docs/      Requirements, architecture, ADRs, and development guidance
```

## Development

Read the relevant documentation in [`docs/`](docs/) before changing architecture or adding dependencies. Use the CMake presets, keep simulation logic independent from graphics APIs, preserve deterministic behavior for fixed seeds, and document measurable performance results.

Formatting and static-analysis configuration is provided through [`.clang-format`](.clang-format), [`.clang-tidy`](.clang-tidy), and the GitHub Actions workflow.

Maintainers can use the [release commands](docs/development/releases.md) to generate
packages, create a draft GitHub release, and publish it after review.

## Contributing

See [`CONTRIBUTING.md`](CONTRIBUTING.md) for contribution guidelines. All assets and dependencies must have documented licenses before distribution.

## License

BettaByte is distributed under the [MIT License](LICENSE). Third-party dependencies and assets remain subject to their own licenses; see [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md).
