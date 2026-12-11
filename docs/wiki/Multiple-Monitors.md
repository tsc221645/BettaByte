# Multiple monitors

Choose whether you want one continuous aquarium or independent aquariums.

| Mode | Result | Where to select it |
| --- | --- | --- |
| One monitor | One normal aquarium window | Esc > Display > Monitor |
| Independent | One fish and settings profile per monitor | Save & open one aquarium per monitor |
| Extended | One fish crosses monitor boundaries in one wide aquarium | One aquarium across all monitors, F11, or `--span` |
| Lively wallpaper | Hosted behind desktop icons | Lively's screen configuration |

## One continuous aquarium

Enable **Esc > Display > One aquarium across all monitors**. The window becomes
borderless and covers the desktop rectangle. The fish, plants and clock share one
simulation and canvas. Disable it to recover the previous window size and position.
With settings closed, **F11** switches between extended and windowed mode. Save
the settings if you want to retain the mode between launches.

```powershell
.\bettabyte.exe --span
```

Monitor coordinates determine the canvas, including displays left of or above
the primary monitor. Unequal heights or gaps leave invisible regions inside that
rectangle; a fish may temporarily swim through one. The clock uses the full canvas;
choose a left or right clock position to avoid the center bezel.

## Independent aquariums

In Display, click **Save & open one aquarium per monitor**. On Windows this saves
the current settings, opens the monitor instances, and closes the original window.
Profiles are named `monitor-1`, `monitor-2`, etc. New profiles inherit the main
settings; existing profiles retain their own appearance. Save independently in
each window. Disable the clock in secondary profiles if you want it on only one screen.

```powershell
.\bettabyte.exe --monitor 1 --profile monitor-1
```

```powershell
.\bettabyte.exe --monitor 2 --profile monitor-2 --seed 1339
```

CLI monitor numbers start at **1**. JSON `display.monitor` starts at **0**, with
`-1` meaning automatic. Explicit `--monitor` overrides a saved extended preference;
`--span` and `--monitor` cannot be used together. Monitor numbers can change when
displays are reconnected; unavailable targets fall back to monitor 1.

The Windows package also includes `start-multimonitor.ps1`. Repeatedly running the
launcher creates additional windows; it does not close previously running aquariums.

## Lively

Choose **Span across screens** in Lively for a single continuous wallpaper. Lively
owns placement; BettaByte's window selector and F11 do not control hosted windows.

For independent colors or clocks, make separate copies of the Lively archive and
change the manifest's `Arguments` to `--wallpaper --profile monitor-1`,
`--wallpaper --profile monitor-2`, etc. Rezip with `LivelyInfo.json` at the root,
then import each copy and assign it to the desired display in Lively. Edit each
profile through the normal application and reapply the corresponding wallpaper.
Do not add `--monitor` to a Lively wallpaper command.

## Screen saver

`BettaByte.scr /s` uses independent windows by default; `/s --span` uses one extended
window. See [Screen saver](Screen-Saver) for profiles, input exit and registration.

Two 1920x1080 displays have been checked locally for placement, spanning and exit.
The maintainer also confirmed the Lively configuration/reapplication workflow on
their computer. Mixed DPI/resolutions, monitor hotplug and other host/display
configurations remain acceptance checks.
