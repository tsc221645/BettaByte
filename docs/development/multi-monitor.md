# Multiple monitors

## One continuous aquarium

In **Esc > Display**, enable **One aquarium across all monitors**. The application
becomes one borderless window covering the desktop rectangle, with a single fish,
camera, clock and simulation. The fish can swim continuously across monitor boundaries.
Press **F11** with the settings panel closed to switch between extended and windowed
view. Save the settings to retain the mode; cancelling previews restores it.
Turning extended mode off restores the previous window size and position.

```powershell
./bettabyte.exe --span
```

`--span` and `--monitor` are mutually exclusive. Explicit `--monitor` overrides a
saved extended preference. JSON uses `display.span_monitors` (default `false`).
`BettaByte.scr /s --span` uses the same continuous canvas without companion processes.
A saved extended preference in the main settings also selects that screen saver mode.
Preview remains confined to its host window.

Monitor positions, including negative coordinates, determine the canvas. Displays
with unequal heights or gaps have invisible areas inside that bounding rectangle;
the fish may temporarily pass through those areas. Monitor arrangement is read live.
The clock uses the full canvas; choose a left or right clock position to keep it away
from the bezel between two side-by-side screens. Mixed DPI still needs validation.

For Lively, choose its spanning arrangement. Lively continues to control window size
and placement; BettaByte renders one continuous aquarium into the resulting host area.
The application does not change Lively settings automatically.

## Desktop application

Open **Esc > Display** and cycle **Monitor** to move the current window. Automatic
keeps normal window placement. Choices are saved with the other settings; cancelling
the panel restores the previous explicit monitor selection. A disconnected or invalid
monitor falls back to monitor 1. Monitor numbers follow raylib's current enumeration,
not permanent hardware identifiers, and can change when reconnecting displays.

On Windows, **Save & open one aquarium per monitor** saves the current settings,
opens independent windows, then closes the original window. Each new window uses
`monitor-1`, `monitor-2`, etc. as its profile and a different simulation seed.
New profiles initially inherit the main settings. Save in each window to retain its
fish, colors, plants, clock, performance settings, and monitor selection separately.
Existing profiles keep their own appearance. Disable the clock in any secondary profile
if you only want it on one display.

The packaged `start-multimonitor.ps1` provides the same Windows launch setup:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File ./start-multimonitor.ps1
```

From a source checkout, use `./scripts/start-multimonitor.ps1` after building Release.
The launcher does not close aquariums that were already running; repeated launches
create additional windows.

Individual instances can also be started explicitly on Windows or Linux:

```powershell
./bettabyte.exe --monitor 1 --profile monitor-1
./bettabyte.exe --monitor 2 --profile monitor-2 --seed 1339
```

CLI monitor numbers start at **1**; JSON `display.monitor` starts at **0**, with `-1`
for automatic placement. Profiles live under the user configuration directory in
`profiles/<name>.json`. Names accept only ASCII letters, digits, hyphens and underscores
(up to 64 characters). Windows device names such as `CON`, `NUL`, `COM1`, and `LPT1`
are rejected on all platforms. `--config` and `--profile` are mutually exclusive.
CLI monitor selection overrides the loaded monitor and can be changed through the panel.

## Lively wallpapers

Lively owns monitor placement. Wallpaper mode ignores saved monitor preferences
and rejects `--monitor`, preventing the application from fighting its host.
Use Lively's per-monitor wallpaper assignment. For independent settings, make separate
copies of the wallpaper archive and change `Arguments` in each `LivelyInfo.json` to
`--wallpaper --profile monitor-1`, `--wallpaper --profile monitor-2`, etc.
Configure those profiles with the normal application, save, then restart the wallpaper.
The regular application can edit a wallpaper profile with `/c --profile monitor-2`.

## Windows screen saver

`BettaByte.scr /s` starts one full-screen aquarium per connected monitor. Saved
`monitor-N` profiles are used when present; other screens inherit the main settings.
An explicit `--config`, `--preset`, or `--profile` shares that appearance across screens.
`/s --monitor 2` targets only that monitor. Preview mode remains a single embedded window.

Windows desktop input ends screen saver operation even if the input went to a different
monitor. The primary process supervises companion processes with a Windows job object;
exiting it closes companions. A change in the monitor count ends the screen saver safely.
No registration or desktop wallpaper changes are performed by the application.

Both independent aquariums and a continuous extended scene are supported.
Local validation used two 1920x1080 monitors: profile windows opened on distinct
screens, screen saver windows exactly covered both monitor rectangles, and a key
event closed the main screen saver and its companion. Startup did not write settings.
The six Debug tests and four Release tests passed, including monitor selector cycling,
profile path validation, and settings round trips.
Extended-mode validation also covered a single 3840x1080 window, repeated F11 transitions,
negative-coordinate layout unit tests, wide-area swimming, and one-window screen saver exit.
Mixed resolutions, negative monitor coordinates, Windows scaling, unplug/reconnect,
and Lively embedding still require acceptance testing before release.
