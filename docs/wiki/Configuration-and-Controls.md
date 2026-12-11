# Configuration and controls

## Shortcuts

| Action | Control |
| --- | --- |
| Open settings; cancel an open panel | **Esc** |
| Toggle one continuous desktop aquarium | **F11**, with settings closed |
| Save an application screenshot | **F12** |
| Close the desktop application | Window close control or **Alt+F4** on Windows |

These shortcuts describe the normal application. Lively-hosted wallpaper hides
settings and screenshot controls; configure it through a separate normal instance.

## Settings panel

| Tab or button | Controls |
| --- | --- |
| Fish | Variety, pigment pattern, palette, size, body/fin/accent colors, metallic effect, Elephant Ear modifier |
| Swim | Speed, activity, roaming, vertical movement, animation, resting, Mystery mode |
| ASCII | Character size, brightness, contrast, monochrome mode and tint |
| Clock | Face, visibility, local date, 12/24-hour time, seconds, AM/PM, size, position and colors |
| Display | Monitor, extended mode, per-monitor launcher, FPS, render height, background and menu opacity |
| Plants button | Add/remove plants, select species, position, size, depth and sway |

Changes preview immediately. **Save** persists and closes the panel. **Cancel** or
Esc restores the opening snapshot. **Restore** previews defaults; Save is still
needed to keep them. Closing the application does not automatically save changes.

## Visual color picker

Click a color swatch or **Change**. The vertical rainbow strip selects hue; the
square selects saturation horizontally and brightness vertically. **Done** keeps
the preview; the picker’s Cancel or Esc restores the previous color. Save in the
main panel is still required. While the picker is open, Esc closes it first.

The menu is translucent. Its opacity is adjustable under Display, while the color
selection square remains opaque. The camera follows the fish into the clear area
during color editing without resetting the swimming simulation.

## Settings files and profiles

| Platform | Default file |
| --- | --- |
| Windows | `%APPDATA%\BettaByte\settings.json` |
| Linux with absolute `XDG_CONFIG_HOME` | `$XDG_CONFIG_HOME/bettabyte/settings.json` |
| Other Linux setups | `~/.config/bettabyte/settings.json` |

Named profiles use a `profiles/<name>.json` subdirectory next to the main file.
Names accept ASCII letters, digits, hyphens and underscores, up to 64 characters.
Paths and Windows device names are rejected. `--config` and `--profile` cannot be combined.

From the folder containing the executable:

```powershell
.\bettabyte.exe --profile monitor-1
```

```powershell
.\bettabyte.exe --config .\my-aquarium.json
```

```powershell
.\bettabyte.exe --preset colors/butterfly
```

A preset opens a preview. Save writes to the selected user configuration/profile,
not back into the bundled preset. Import/export in the panel can exchange JSON
settings. Remove private paths before sharing a file or screenshot.

## Invalid files

Missing fields use defaults; old schema-version-1 files remain supported. Invalid
types and ranges produce diagnostics and repairs where possible. Malformed,
unsupported-version, oversized, or excessively nested files fall back to defaults.
Reads are limited to 64 KiB and 64 nesting levels.

See [fish](Fish-Varieties-and-Colors), [plants](Plants-and-Mystery-Mode),
[clocks](Clock-Styles), and [multiple monitors](Multiple-Monitors).
