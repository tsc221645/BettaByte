# Lively Wallpaper

Lively hosts BettaByte behind desktop icons and application windows. The Windows
taskbar retains its existing settings, including automatic hiding. A regular
BettaByte window, even in extended mode, does not attach itself to the desktop.

## Install the compatible free edition

1. Download Lively from its
   [official GitHub releases](https://github.com/lively-community/lively/releases/latest).
2. Under **Assets**, choose the Windows **`.exe` installer**, not `.msix`.
3. If the Microsoft Store edition is running, quit it from the system tray first.
4. Install and open the GitHub installer edition.

Lively is free and open source. No paid wallpaper application or subscription is
required. The Microsoft Store/MSIX edition cannot run application wallpapers such
as BettaByte; see the
[official distribution comparison](https://github.com/lively-community/lively/wiki/Differences-Between-Distributions).

## Import BettaByte

1. Obtain `BettaByte-0.1.0-Lively.zip` from a release or local `build/packages/`.
2. In Lively, choose **Add Wallpaper > Choose a file**; wording may differ by language.
3. Select that ZIP **without extracting it**.
4. Confirm the import, then select BettaByte in the library.

Use the ZIP ending in `-Lively.zip`, rather than the portable application ZIP or
the installer. Importing only adds it to your local Lively library. It does not
publish it online, require a Git commit, or install the normal application.

The ZIP has `LivelyInfo.json` at its root and launches the bundled executable with
`--wallpaper`. Lively controls window placement and resizing.

## Extend the aquarium across monitors

Open Lively's screen configuration and choose **Span across screens** for one
continuous aquarium. A duplicate arrangement repeats an aquarium on each screen.
For independent appearances, use the profiles described in [Multiple monitors](Multiple-Monitors).
F11 and BettaByte's normal Display controls do not change Lively's arrangement.

## Change the wallpaper's appearance

1. Open the normal BettaByte application from the Start menu or a portable folder.
2. Press **Esc**, change fish, plants, colors, clock, or rendering settings.
3. Click **Save**.
4. In Lively, close the active BettaByte wallpaper and apply it again from the library.

Both applications use the same main configuration when running as the same
Windows user. If you only imported the Lively ZIP, install or extract the normal
application separately to access its settings panel.

Settings are loaded at startup. There is no live reload or BettaByte control panel
inside Lively's **Customize Wallpaper** yet. You do not need to reimport the ZIP
for a settings-only change. Named wallpaper profiles need to be edited by name:

```powershell
.\bettabyte.exe /c --profile monitor-2
```

The corresponding wallpaper manifest must use `--wallpaper --profile monitor-2`.
An entry using only `--wallpaper` continues to load the main settings.

## Update the wallpaper program

Import the **new version's Lively ZIP** as a new library entry, test it, then remove
the old entry when satisfied. Retain any custom profile arguments. Updating the
normal installed application does not replace the executable Lively previously
imported. User settings and profiles live outside the ZIP.

## MSIX error

If you see **`Program wallpaper on MSIX package not allowed`** or
**`WallpaperPluginNotFoundException`**, quit the Store/MSIX edition and open the
GitHub `.exe` installer edition. Reimport the Lively ZIP there.

Wallpaper rendering is capped at 30 FPS and pauses while minimized. It keeps
animating without focus. The maintainer reported successful import, configuration,
and reapplication on their Windows computer on December 11, 2026. Host-specific
pause rules and other display configurations still need testing; automatic pause
behind fullscreen games is not promised.

See [Troubleshooting](Troubleshooting) and the
[upstream application wallpaper guide](https://github.com/lively-community/lively/wiki/Application-Wallpaper).
