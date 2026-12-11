# Releasing BettaByte

Commands below are for PowerShell at the repository root. Run each step separately
and stop if it fails. They are instructions for the maintainer; reading this guide
does not create a tag or publish anything.

## Generate local packages before committing

Install CMake, Ninja, a C++20 compiler and NSIS. Ensure `makensis.exe` is on PATH;
the helper also recognizes a normal NSIS installation or the existing local
`build/package-tools/nsis-3.11` tool directory. Close any aquarium running from
`build/release/` before rebuilding. An installed copy in Program Files is separate.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\package-release.ps1
```

This configures Release, checks CMake/header version agreement, builds, runs the
Release tests, and generates these files in `build/packages/` for version 0.1.0:

| File | Purpose |
| --- | --- |
| `BettaByte-0.1.0-Windows-AMD64.exe` | Windows installer |
| `BettaByte-0.1.0-Windows-AMD64.zip` | Portable application; extract the whole folder |
| `BettaByte-0.1.0-Lively.zip` | Import directly into Lively's GitHub installer edition |
| `SHA256SUMS.txt` | SHA-256 hashes for those three packages |

The platform suffix follows CMake's system/processor values; names above describe
the current Windows AMD64 build. Each invocation stages packages in a fresh build
directory. Existing older-version downloads may remain in the output folder, but
only the three newly generated packages enter the checksum list. Local builds may
include uncommitted work; use tagged CI artifacts for the published release.

For only the Lively archive after building Release:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\package-lively.ps1
```

See the [wallpaper guide](wallpaper.md) for installation, MSIX errors, configuration,
monitor spanning, and updating an imported wallpaper.

## Prepare the version and merge

Update the version in `CMakeLists.txt` and all version constants in
`src/core/version.h`, then update `CHANGELOG.md`. Keep version-dependent tests and
download examples consistent. Commit these changes on a feature branch, open a PR,
wait for required checks, and merge it into `main`. The packaging workflow must be
merged too. Do not publish local development binaries as tagged CI output.

Install GitHub CLI if needed, reopen PowerShell so PATH updates, then authenticate:

```powershell
gh auth login
```

After merging, start from a clean checkout of the intended release commit:

```powershell
git switch main
```

```powershell
git pull --ff-only
```

```powershell
git status --short
```

Resolve any listed changes before tagging. Set the tag to match the merged CMake
version; the example below is for 0.1.0. Use a new version for subsequent releases.

```powershell
$releaseTag = 'v0.1.0'
```

Creating and pushing this tag is the first remote release action. Do not move or
overwrite an existing published version tag.

```powershell
git tag -a $releaseTag -m "BettaByte $releaseTag"
```

```powershell
git push origin $releaseTag
```

## Build the tagged commit in GitHub Actions

The workflow is manually dispatched; pushing a tag alone does not start it.

```powershell
gh workflow run package.yml --ref $releaseTag
```

```powershell
gh run list --workflow package.yml --branch $releaseTag --event workflow_dispatch --limit 5
```

Copy the ID of the run you just started:

```powershell
$runId = Read-Host 'Enter the packaging run ID'
```

```powershell
gh run watch $runId --exit-status
```

Continue only after success. Check that the run built the tag's commit:

```powershell
git rev-list -n 1 $releaseTag
```

```powershell
gh run view $runId --json headSha --jq '.headSha'
```

The two SHAs must match. Download this run's artifact to a new directory, keeping
it separate from local build packages:

```powershell
$releaseDir = Join-Path 'build/releases' "$releaseTag-$runId"
```

```powershell
gh run download $runId --name BettaByte-Windows --dir $releaseDir
```

Verify the artifact's recorded hashes (this detects file changes, not publisher identity):

```powershell
Get-Content (Join-Path $releaseDir 'SHA256SUMS.txt') | ForEach-Object { $expected, $file = $_ -split '\s+', 2; $actual = (Get-FileHash -LiteralPath (Join-Path $releaseDir $file) -Algorithm SHA256).Hash; if ($actual -ine $expected) { throw "Checksum mismatch: $file" }; Write-Output "OK $file" }
```

Test these downloaded packages: installation and removal, portable launch, SCR
preview and input exit, multi-monitor behavior, and import into Lively's GitHub
edition. Different DPI/resolutions and a clean Windows machine remain acceptance
checks. Packages are unsigned unless a signing step has been explicitly configured.

## Create a draft and review it

The checksums list identifies the exact three packages, avoiding unrelated files:

```powershell
$assets = @(Get-Content (Join-Path $releaseDir 'SHA256SUMS.txt') | ForEach-Object { Join-Path $releaseDir ($_ -split '\s+', 2)[1] }) + @((Join-Path $releaseDir 'SHA256SUMS.txt'))
```

```powershell
gh release create $releaseTag @assets --verify-tag --draft --title "BettaByte $releaseTag" --generate-notes
```

```powershell
gh release view $releaseTag --web
```

Edit the draft notes before publishing. Explain which download to choose, link the
[wallpaper instructions](wallpaper.md), document known limitations, and state any
remaining acceptance checks. Generated notes alone are not installation instructions.
GitHub CLI behavior is documented in [gh release create](https://cli.github.com/manual/gh_release_create).

## Publish when ready

The next command makes the draft release public. Run it only after reviewing the
notes, testing the attached downloads, and deciding that this version is ready:

```powershell
gh release edit $releaseTag --draft=false
```

For an early testing release, use this command instead to mark it as a prerelease:

```powershell
gh release edit $releaseTag --draft=false --prerelease
```

Future versions repeat the process with a new version/tag and new artifacts.
Users install the new installer or replace their portable folder. Lively users
import the new Lively ZIP; restarting an old imported entry does not update its
bundled executable. Saved user settings and profiles are kept outside the packages.
There is currently no automatic update client.
