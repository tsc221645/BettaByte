# Installation

## Choose a download

When a release is available, get it from
[BettaByte Releases](https://github.com/tsc221645/BettaByte/releases).
The following are the generated filenames for version 0.1.0:

| File | Use |
| --- | --- |
| `BettaByte-0.1.0-Windows-AMD64.exe` | Install the normal Windows application |
| `BettaByte-0.1.0-Windows-AMD64.zip` | Run the normal application without installation |
| `BettaByte-0.1.0-Lively.zip` | Import into Lively as an animated wallpaper |
| `SHA256SUMS.txt` | Verify downloaded package hashes |

These names describe build outputs, not a promise that a release already exists.
See [project status](Project-Status-and-Roadmap) for the current availability.

## Windows installer

1. Download the installer for the release you want.
2. Run it and follow the installation wizard.
3. Open **BettaByte** from the Start menu.
4. Press **Esc** to open settings, then click **Save** after making changes.

The application should open its own window without an accompanying terminal.
Packages are currently unsigned. Only use the project's announced download
channels; checksums detect changed files but do not establish publisher identity.

## Windows portable package

1. Extract the entire portable ZIP into a stable folder you can access.
2. Keep `bettabyte.exe`, `BettaByte.scr`, `shaders`, `presets`, branding assets,
   and license notices together.
3. Open `bettabyte.exe` from that extracted folder.

Do not launch it inside the ZIP or copy only the executable elsewhere. Settings
are saved separately under `%APPDATA%\BettaByte`, not in the installation folder.
The executable finds its bundled resources even when started from another directory.

## Before the first release

Maintainers can build local packages from the repository root:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\package-release.ps1
```

This requires a configured Windows C++ build environment and NSIS. Outputs go to
`build/packages/`. Alternatively, run **Windows packages** in GitHub Actions and
download its `BettaByte-Windows` artifact. Build artifacts are development outputs;
prefer a tested, tagged release for ordinary installation once one is published.

## Build from source

CMake 3.25+, Ninja, a C++20 compiler, and the platform's raylib build dependencies
are needed. The first configure may download dependencies; the application runs offline.

```powershell
cmake --preset debug
```

```powershell
cmake --build --preset debug
```

```powershell
.\build\debug\bettabyte.exe
```

On Linux, the corresponding executable is `./build/debug/bettabyte`; the desktop
application can be built from source. The Windows SCR/installer and Lively steps
do not apply to Linux. Linux wallpaper adapters and an installer are not provided.

Next: [configure the aquarium](Configuration-and-Controls),
[set up Lively](Lively-Wallpaper), or [use multiple monitors](Multiple-Monitors).
