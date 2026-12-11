# Development and releases

## Build and test

From the checkout root:

```powershell
cmake --preset debug
```

```powershell
cmake --build --preset debug
```

```powershell
ctest --preset debug --output-on-failure
```

Use `release` instead of `debug` for Release. Optional native graphics tests need
an OpenGL display and `-DBETTABYTE_GRAPHICS_TESTS=ON` at configuration time. They
are disabled by default for headless CI.

The required GitHub checks are **build (ubuntu-24.04)**, **build (windows-2022)**,
**quality**, and **sanitizer**. The sanitizer job uses AddressSanitizer and
UndefinedBehaviorSanitizer. Passing tests do not establish the absence of all
vulnerabilities. The [security review](https://github.com/tsc221645/BettaByte/blob/main/docs/development/security-review.md)
records scope, dependency assessment, feature removal, test evidence and limitations.

## Generate Windows packages

Install the compiler/build tools and NSIS, close any executable running from
`build/release/`, then run:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\package-release.ps1
```

The helper builds and tests Release, creates an installer, portable ZIP and Lively
ZIP, and writes `SHA256SUMS.txt` under `build/packages/`. It neither creates a tag
nor publishes a release. Runtime settings and profiles are not bundled.

To regenerate only the wallpaper archive after building Release:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\package-lively.ps1
```

The **Windows packages** GitHub workflow is manually dispatched and produces the
same categories of artifacts. It does not publish them as a release automatically.

## Release sequence

1. Update the CMake version, all constants in `src/core/version.h`, affected tests,
   download examples and changelog on a feature branch.
2. Open a PR and merge after the required checks pass.
3. Tag the reviewed release commit without overwriting an existing version tag.
4. Dispatch the packaging workflow at that tag and verify its run SHA matches.
5. Download that run's artifacts and verify their checksums.
6. Test installation/removal, portable startup, screen saver, monitor behavior and
   Lively import on the intended Windows environments.
7. Create a draft GitHub release, attach the three packages and checksums, and
   review its notes. Publish or mark as a prerelease when ready.

The complete copyable commands are maintained in the repository's
[release guide](https://github.com/tsc221645/BettaByte/blob/main/docs/development/releases.md).
Use tagged CI artifacts for a published release rather than uncommitted local builds.
The generated packages are currently unsigned unless signing is configured separately.

## Maintenance and updates

Keep settings schema compatibility or provide an explicit migration. Keep older
downloads available for rollback and explain behavior changes in release notes.
There is no automatic update client. Users install the new application package;
Lively users separately import the new Lively ZIP. Screen saver registration
must continue pointing to a stable location after updates.

Contribution and reporting:
[Contributing](https://github.com/tsc221645/BettaByte/blob/main/CONTRIBUTING.md),
[Code of Conduct](https://github.com/tsc221645/BettaByte/blob/main/CODE_OF_CONDUCT.md),
[Security Policy](https://github.com/tsc221645/BettaByte/blob/main/SECURITY.md), and
[issues](https://github.com/tsc221645/BettaByte/issues).

Project progress belongs in [Project status and roadmap](Project-Status-and-Roadmap).
