# Troubleshooting

## Lively says program wallpaper on MSIX is not allowed

`Program wallpaper on MSIX package not allowed` and
`WallpaperPluginNotFoundException` indicate the Store/MSIX edition cannot host
BettaByte's executable. Quit that edition and install the free GitHub **`.exe`**
edition from [official Lively releases](https://github.com/lively-community/lively/releases/latest).
Then import the ZIP ending in `-Lively.zip`. See [Lively Wallpaper](Lively-Wallpaper).

## A wallpaper download asks for payment

The official Lively project is free and open source. Use its GitHub releases
linked above; a paid wallpaper product is not required for BettaByte.

## The fish covers the desktop icons or taskbar

Running `bettabyte.exe --span` creates an extended application window. It does
not attach to the desktop. Import the dedicated Lively archive through Lively
and let it host the aquarium behind icons. An automatically hidden taskbar still
follows your Windows settings.

## Saved changes do not appear in the wallpaper

Click **Save** in the normal BettaByte application. Close and reapply the active
wallpaper through Lively. Check that both processes run as the same Windows user
and use the same profile. The wallpaper reads settings at startup; Customize
Wallpaper integration and live reload are not implemented.

## Updating BettaByte did not update the Lively entry

Lively has its own imported executable. Import the new release's Lively ZIP and
apply that new entry. Preserve custom profile arguments. A settings-only change
needs a restart; a program update needs the new archive.

## Two fish appear instead of one crossing screens

Independent instances or duplicate wallpapers each have their own fish. Choose
**One aquarium across all monitors** in the normal application, or **Span across
screens** in Lively, for one continuous simulation. Close extra instances you
started previously. See [Multiple monitors](Multiple-Monitors).

## BettaByte exits immediately or no window appears

Extract the whole portable archive and keep shaders, presets and assets beside
the executable. Prefer a current package. To capture diagnostics from its folder,
paste these commands separately into PowerShell:

```powershell
& .\bettabyte.exe *> .\run.log
```

```powershell
Write-Output "Exit code: $LASTEXITCODE"
```

```powershell
Get-Content .\run.log
```

For a source checkout, use `& .\build\debug\bettabyte.exe` in the first command.
An empty log may indicate failure before application startup. Earlier MinGW builds
could load an incompatible threading DLL from Conda; current MinGW packages use
static runtimes. Include the exit code and installation source in a bug report.

## The build says no work to do

Ninja considers the selected build current. Confirm you are in the intended
checkout/branch and starting that build's executable, rather than an older
installed copy. Rebuilding does not update the executable already imported by Lively.

## Windows cannot replace the executable while building

Save desired settings and close the instance running from that build directory,
then rebuild. An installed copy in Program Files is a different executable.
Do not terminate unrelated processes to resolve a file lock.

## Settings are missing or reset

Check the Windows user and profile selected. Invalid JSON, unsupported versions,
files above 64 KiB or nesting above 64 levels fall back to defaults with a
diagnostic. Missing fields in supported files use defaults. Keep a copy of the
file before editing it manually.

## Report a problem

Use the [bug-report form](https://github.com/tsc221645/BettaByte/issues/new?template=bug_report.yml).
Include the version/commit, package type, Windows/GPU versions, display layout,
reproduction steps, expected behavior, exit code and sanitized evidence. Remove
personal paths and private information. Security reports follow the
[security policy](https://github.com/tsc221645/BettaByte/blob/main/SECURITY.md).
