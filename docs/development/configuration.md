# Configuration and controls

## Interactive settings

Press Esc to open the native panel. The five tabs are Fish, Swim, ASCII, Clock,
and Display; the **Plants** button at the upper right opens the plant editor.
Drag the sliders, click toggles, or cycle the clock-position button.
Window minimum size is 800 by 720 to keep controls usable.

- Fish: size, scale-pattern intensity, and independent body/fin colors.
- Swim: speed, activity, screen roaming, vertical movement, animation intensity,
  and minimum/maximum rest duration.
- ASCII: character size, brightness, contrast, monochrome rendering and tint.
- Clock: visibility, 12/24-hour format, seconds, AM/PM, reserved swimming space,
  size, position, and separate digit/second colors. AM/PM is hidden in 24-hour mode.
- Display: target FPS, internal render height, and background color.

Display also includes Menu opacity (0.2 to 0.9, default 0.55). The panel and
control backgrounds are translucent while text and color swatches remain clear.
The picker opens inside the panel rather than covering the open swimming area.
Its color square and hue strip stay opaque so the background cannot distort the
color being selected. The setting persists as `display.menu_opacity`.

During color selection the inspection camera follows the swimming fish into the
clear area left of the panel. Closing the picker returns the view smoothly; it
does not reset or teleport the simulated fish.

Swim includes Vertical movement (`fish.vertical_activity`, 0 to 1, default 0.8).
Higher values favor destinations in alternating upper/lower bands with shorter
horizontal legs. Lower values favor level swimming; wall avoidance can still
adjust height. Arriving fish slow down, heading changes have acceleration limits,
and resting fish gradually level out. Increasing the setting does not add a fixed
up/down sine wave or move the fish outside its safe viewing envelope.

**Mystery mode** in Swim alternates travel with four to seven rapid vertical-axis
rotations and two to four longitudinal rolls at a fixed position, then picks
another random stop. It defaults to off and is saved as `fish.mystery_mode`.
Turning it off resumes normal swimming without teleportation and recovers upright.
The **Plants** editor adds any of eight forms, with independent instance placement,
size and depth controls. Fish variety/size and Mystery framing do not change the
plants' visible scale. See [plants and Mystery mode](plants-and-mystery.md) for
the reference mapping, controls, data contract and behavior limits.

Click any color swatch or Change row to open the visual picker. The square controls
saturation (left to right) and brightness (bottom to top); the vertical rainbow
strip selects hue. Dragging previews the color immediately. The swatch and hex
code show the current value without requiring numeric RGB adjustments.

Done keeps the preview and closes the picker. Its Cancel button or Esc restores
the color from when the picker opened. Clicking outside closes it while keeping
the preview; the same click does not activate controls behind it. While the picker
is open, Esc closes it first; a second Esc cancels the whole settings panel.
Save in the main panel is still required to persist changes. No JSON format
change is needed: colors remain `#RRGGBB` in configuration files.

The Fish tab also has previous/next controls for variety, pigment pattern, and common
color palette, plus an accent-color picker, metallic-highlight intensity, and an
Elephant Ear modifier. Applying a common-color palette changes only pigmentation,
not variety, swimming, clock, or display settings. Manual color changes show the
palette as Custom. See [the variety guide](betta-varieties.md) for details.

New optional version-1 fish fields are `variety`, `color_pattern`, `accent_color`,
`metallic`, and `elephant_ears`. Old files remain valid with Halfmoon/Bicolor defaults.
Variety and pattern IDs are stable lowercase strings, as listed in the schema.
Unknown IDs report a repair diagnostic and retain defaults.

Changes preview immediately. Save saves and closes the panel. Cancel/Esc
restores the opening snapshot without restarting simulation. Restore previews
defaults and requires Save to persist. Window close does not implicitly save.

### Clock styles

In Clock, click the Style button to cycle through:

- Digital ASCII: large character-built digits, separate seconds, and minute ticks.
- Compact: a single text line for time, seconds, and optional AM/PM.
- Seven segment: traditional digital segments drawn from ASCII `_` and `|` characters.
- Analog ASCII: character dial with hour/minute hands, an optional seconds hand,
  and a formatted digital caption. The face is 12-hour; the caption honors 12/24 hours.
- Terminal relief: slanted ASCII segments with depth strokes and full-size seconds.
- Pixel ASCII: a character-cell matrix with bright active and dim inactive pixels.

All styles support the existing color, size, position, visibility, and seconds
settings. **Show date** adds a local weekday/date line to any face; it defaults
to off for existing configurations. Each style reports its own bounds, including
the date and seconds, for the reserved swimming strip.
`clock.style` values 0 through 5 follow the order above. Missing style fields retain
the original digital ASCII clock; invalid numeric styles are clamped to the range.
Style changes are previews until saved, and Cancel restores the previous choice.

Clock-style validation covers all six JSON round trips, date persistence, default compatibility,
invalid style clamping, the panel selector and cancellation, saved selection,
midnight/noon formatting, and 24-hour output without seconds. The optional graphics
test exports `clock-styles-preview.png` from its off-screen test target for manual
inspection; this one-time diagnostic readback is not part of the runtime render loop.

Try the reference-inspired faces directly from the repository root:

```powershell
.\build\debug\bettabyte.exe --preset clocks/terminal
.\build\debug\bettabyte.exe --preset clocks/pixel
```

They use original character layouts inspired by the supplied examples, without
copying third-party artwork or fonts. The date uses English weekday/month labels
and the same local system time as the clock.

## Files and presets

Windows uses `%APPDATA%\BettaByte\settings.json`. Linux uses
`$XDG_CONFIG_HOME/bettabyte/settings.json` if XDG_CONFIG_HOME is absolute, otherwise
`~/.config/bettabyte/settings.json`. `--config path.json` selects an alternative
read/write file. `--preset crimson` loads a repository preset into the live preview;
saving writes to the selected user configuration, never back to the preset.

The editable exchange path in the panel defaults to `exchange.json` beside the
settings file. Import loads it as a preview; Export writes the current values
to that path. Export replaces an existing file at the user-selected path. The field
supports typed ASCII paths, with Backspace to edit. Native file dialogs and a full
Unicode path-entry widget are deferred.

The preset button loads the named preset and advances its label to the next choice:
Midnight, Crimson, Ghost, Terminal, Natural, Galaxy. These currently style the fish,
clock, and ASCII output; environmental geometry is not added by a preset.

## Data contract

`schemas/settings.schema.json` describes schema version 1. Sections are `fish`,
`ascii`, `clock`, `plants`, and `display`. Colors are `#RRGGBB`. Clock positions are 0 top
center, 1 top left, 2 top right, and 3 bottom center. Missing values use defaults;
invalid fields are replaced or clamped with a diagnostic. `rest_max` is raised to
`rest_min` when necessary. The starter preset's `aquarium.background` and
`performance.target_fps` remain compatible; unsupported environment fields are ignored.

Invalid syntax, oversized input, and unsupported schema versions recover to defaults
and report an error. They are not overwritten automatically. Missing optional user
files use defaults; explicit missing presets/imports report errors. Saves use a
temporary file and replacement; this is not a guarantee against every power-loss
or concurrent-process scenario. Only one application instance should edit a file.

## Swimming and presentation

The default fish is 75% of its previous size. Camera-derived bounds account for
aspect ratio, closest depth, full tail/fin extent, and a configurable clock strip.
Size changes or resizes can reposition the fish inside its new safe envelope.
Ordinary color and clock-format changes do not restart it.

Seeded variable waypoint distances, rest durations and cruising speeds vary the
motion. Forward thrust follows bounded heading changes, with speed-dependent body
waves and independent fins. Wall anticipation supplements the final position clamp.
This remains stylized steering rather than a biological or fluid simulation.

`fish.roaming` (0 to 1, default 0.9) controls waypoint spread and the likelihood
of crossing to the opposite side. In **Swim**, adjust **Screen roaming**
for this behavior; **Vertical movement** controls the height variation separately.
Most arrivals continue into another leg, with occasional configured rests.

## Captures

Press **F12** to save a PNG in `captures/` relative to the working directory.
These personal captures are ignored by Git. The [curated gallery](../gallery/README.md)
contains reviewed application images and comparison sheets; its refresh script
builds, tests, captures, and records provenance without committing or publishing.

For a single diagnostic capture, run from the repository root:

```powershell
.\build\debug\bettabyte.exe --preset colors/butterfly --seed 1337 --capture captures/example.png --capture-at 24
```

`--capture-at` accepts 0 to 600 simulated seconds (default 12). The simulation
advances in fixed steps and freezes for the still; this is not a performance test.
Add `--capture-settings` to show the panel. App captures include the local clock;
identical seeds and simulation times do not guarantee identical image bytes.

## Verification

Imported configurations are limited to 64 KiB, including the actual bytes read,
and at most 64 levels of JSON nesting. Excessively deep input is rejected before
building an unbounded object tree. Invalid files fall back to defaults with a diagnostic.

Run `ctest --preset debug` for deterministic simulation and configuration tests.
Assertions in the simulation executable now run in Release as well. Configuration
tests cover partial files, types/ranges, malformed/future/oversized files, round trips,
replacement, and reported write failures using isolated temporary directories.

An optional graphics interaction test exercises real raylib input events for sliders,
Cancel, Save, Restore, invalid import, export, and clock visibility:

```text
cmake --preset debug -DBETTABYTE_GRAPHICS_TESTS=ON
cmake --build --preset debug
ctest --preset debug
```

It requires an OpenGL display and remains off by default for headless CI.
`BETTABYTE_SETTINGS_PREVIEW=1` opens the panel at startup for capture inspection;
`BETTABYTE_CAPTURE=preview.png` saves a frame and exits. Both are diagnostic hooks.

The implementation was checked locally on Windows with MinGW: Debug build and
three CTest executables passed (including the optional UI interaction test);
Release build and both default CTest executables passed. Actual captures of the
panel and Crimson preset were inspected. Clang-format 18 passed; CI YAML and the
analysis-step script were syntax-checked. The analysis step now selects project
files from compile_commands.json so disabled optional tests are not analyzed with
missing include flags. Linux builds, sanitizer runs, performance measurements, and
extended visual review of swimming remain to be performed for this increment.

The Release build emitted warnings in raylib's bundled jar_mod audio loader; no
project warnings were suppressed to hide them. A Python JSON Schema validation
attempt could not run because jsonschema is not installed locally; JSON syntax
was checked and runtime type/range behavior is covered by the native tests.
