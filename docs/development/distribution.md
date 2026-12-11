# Windows distribution

## Build packages

From the repository root:

```powershell
cmake --preset release
cmake --build --preset release --parallel
ctest --preset release --output-on-failure
cpack --config build/release/CPackConfig.cmake -B build/packages -G ZIP
```

With NSIS installed and `makensis` on PATH, generate the installer:

```powershell
cpack --config build/release/CPackConfig.cmake -B build/packages -G NSIS
```

The Windows package contains `bettabyte.exe`, `BettaByte.scr`, shaders, presets,
and license notices. The application uses the Windows GUI subsystem to avoid
opening a console on launch. Extract the entire portable folder before running it. Resources
are resolved relative to the application directory; explicit configuration/import
paths remain relative to the caller when supplied that way. Settings stay in
`%APPDATA%/BettaByte` and are not part of the installed program files.

The manually dispatched **Windows packages** workflow builds, tests and uploads
ZIP/NSIS packages plus SHA-256 checksums as workflow artifacts. It does not publish
a GitHub release, create a tag, sign packages, or upload to a store. MSVC packaging
uses the static runtime; MinGW uses the static runtime configuration in CMake.

## Screen saver

`BettaByte.scr /s` starts borderless full-screen operation and exits on keyboard or
mouse activity after a brief startup grace period. `/c` opens the ordinary settings
panel. `/p <HWND>` embeds the preview into a valid Windows parent window; a closed
parent ends the preview. `/c:HWND` and `/p:HWND` forms are accepted as well.

Keep the SCR beside its resources. To register a portable installation, use Windows'
Install action on the SCR or run the following with the actual stable installed path:

```powershell
rundll32.exe desk.cpl,InstallScreenSaver "C:\path\to\BettaByte.scr"
```

Registration is an explicit user action. The installer does not silently replace
the user's chosen screen saver. Windows manages idle activation and lock-screen
security; BettaByte does not implement a password or replace the secure lock screen.
The Windows screen saver starts an independent aquarium per monitor; see the
[multi-monitor guide](multi-monitor.md). Extended mode uses a continuous canvas with
`/s --span`. Automatic registration during installation is not provided.

Local validation covered the portable ZIP from an unrelated working directory,
configuration mode, invalid preview handles, and generated ZIP/NSIS packages.
Native parent verification and parent-close lifecycle tests passed after replacing
an inconclusive external child-discovery probe. Interactive testing in Windows Screen Saver Settings is still required before
publishing the SCR as a stable release. Installer install/uninstall, signing, and
clean-machine compatibility also remain release acceptance checks.

## Release and maintenance

See [releasing BettaByte](releases.md) for copyable PowerShell commands, CI artifact
downloads, checksum verification, draft releases, and publication.

1. Merge reviewed changes only after required CI checks pass.
2. Update the project version and `src/core/version.h` together, plus the changelog.
3. Build packages and test the extracted ZIP on a clean Windows machine, including
   launch from an unrelated working directory, configuration, SCR preview, input
   exit, installation and uninstallation.
4. Sign release binaries/installers with the maintainer's signing identity when
   available, verify checksums, then create the release/tag and attach the binaries.
5. Announce changes and preserve the previous release for rollback. Keep user
   settings compatible or provide an explicit migration before changing the schema.

GitHub releases initially use manual downloads. There is no automatic update client
in BettaByte yet. itch/Steam publishing needs account configuration and separate
approval; external SCR registrations must continue pointing to a stable installed
location after updates. No credentials or signing certificates belong in the repo.
