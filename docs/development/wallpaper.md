# Wallpaper and application branding

## Use BettaByte as a wallpaper

Lively Wallpaper is free and open source. Download the **installer edition** from
[the official GitHub releases](https://github.com/lively-community/lively/releases/latest).
Under **Assets**, choose its Windows **`.exe` installer**, rather than a `.msix` package.
The Microsoft Store/MSIX edition cannot run application wallpapers such as BettaByte;
see the [official distribution comparison](https://github.com/lively-community/lively/wiki/Differences-Between-Distributions).
No paid wallpaper application or subscription is required.

1. Install and open the GitHub installer edition of Lively. If the Store edition is
   running, quit it from its system tray icon first, then open the newly installed edition.
2. Download the **Lively ZIP** from a BettaByte release, for example
   `BettaByte-0.1.0-Lively.zip`. For a local build, find it in `build/packages/`.
3. In Lively, choose **Add Wallpaper > Choose a file** (wording may vary with language)
   and select that ZIP **without extracting it**. The regular portable ZIP and the
   BettaByte installer are different downloads; use the one ending in `-Lively.zip`.
4. Confirm the import, then select BettaByte from the wallpaper library.
5. Open Lively's screen configuration. Select one monitor, or choose **Span across
   screens** for one continuous aquarium across all monitors. A duplicate arrangement
   repeats the aquarium instead of letting one fish cross between screens.

Importing adds the wallpaper to your local library. It does not publish anything
online, require a commit, or install the normal BettaByte application.
Lively hosts the aquarium behind desktop icons and application windows. The Windows
taskbar follows your existing settings, including automatic hiding.

The archive contains `LivelyInfo.json` at its root. Lively starts
`bettabyte.exe --wallpaper`; it controls placement and resizing. Running `--wallpaper`
or `--span` directly opens an application window and does not attach it to the desktop.

## Change fish, plants and clock settings

1. Open the regular BettaByte application from the Start menu or an extracted portable
   package. Install/download it separately if you only imported the Lively ZIP.
2. Press **Esc**, change your settings, and click **Save**.
3. In Lively, close the active BettaByte wallpaper, then apply it again from the library.
   A full restart of Lively also reloads it. Importing the ZIP again is unnecessary for
   settings changes.

The application and wallpaper share `%APPDATA%\BettaByte\settings.json` when running
under the same Windows user. Changes are read at startup. There are currently no
BettaByte controls in Lively's **Customize Wallpaper** panel and no live settings reload.
For independent monitor profiles, see [multiple monitors](multi-monitor.md). For example,
run the following from the directory containing an extracted or installed executable:

```powershell
.\bettabyte.exe /c --profile monitor-2
```

This edits the `monitor-2` profile; the corresponding wallpaper must use
`--wallpaper --profile monitor-2` in its manifest. A normal wallpaper without a profile
continues using the main settings file. For a single extended aquarium, configure
the main settings and choose spanning in Lively, which owns the monitor arrangement.

## Troubleshooting and updates

- **`Program wallpaper on MSIX package not allowed` / `WallpaperPluginNotFoundException`:**
  quit the Store/MSIX edition and use the GitHub `.exe` installer edition. Paying for
  another app does not resolve this distribution limitation.
- **A page asks for payment:** use the official GitHub download linked above. The
  official project describes Lively as free and open source.
- **The aquarium opens over the desktop:** import the Lively ZIP through Lively;
  launching the executable directly does not create a desktop wallpaper.
- **Settings do not change:** save in BettaByte, confirm the wallpaper uses the same
  Windows user/profile, then close and reapply the active wallpaper.
- **Only one display is used:** select Lively's spanning arrangement. BettaByte's
  normal Display toggle and F11 do not control a Lively-hosted window.
- **A new BettaByte version is available:** download and import its new Lively ZIP,
  test the new library entry, and remove the old entry when satisfied. Keep the same
  profile arguments if you customized them. User settings stay outside the ZIP;
  updating the normal application alone does not replace Lively's imported executable.

Wallpaper mode hides settings and screenshot hints, permits host resizing, caps
rendering at 30 FPS, and pauses rendering while minimized. It continues animating
without focus. Fullscreen application detection and host-specific pause behavior
require validation in Lively; BettaByte does not implement Lively playback IPC.

## Build the wallpaper archive

```powershell
cmake --preset release
cmake --build --preset release
powershell -NoProfile -ExecutionPolicy Bypass -File ./scripts/package-lively.ps1
```

The script stages the Runtime installation under `build/` and creates the archive
under `build/packages/`. The Windows packages workflow also includes this archive.
Import and monitor behavior still need a manual check with an installed Lively host.
For release generation and publishing commands, see [releasing BettaByte](releases.md).

## Branding

`Bettabyte.ico` is embedded into the Windows executable and screen saver, and used
by the installer and uninstaller. `Bettabyte.png` supplies the application window
icon and Lively thumbnail. Both are included in Windows packages. Replace the
source assets and rebuild to update the branding; existing installed copies need
the updated installer. Windows may cache shortcut icons until Explorer refreshes.
