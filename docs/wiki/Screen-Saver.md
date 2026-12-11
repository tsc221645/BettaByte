# Windows screen saver

Windows packages include **`BettaByte.scr`** beside `bettabyte.exe` and the runtime
resources. Keep them together in a stable installation directory.

## Try it before registration

From the package folder:

```powershell
.\BettaByte.scr /s
```

The screen saver runs borderless and exits on keyboard or mouse activity after a
brief startup grace period. Windows desktop input is checked even when activity
occurs on another monitor. Windows manages idle activation and lock-screen security;
BettaByte does not implement a password or replace the secure lock screen.

## Select the screen saver in Windows

Use Windows' **Install** action on the SCR file, or run the following after
replacing the sample path with its actual stable location:

```powershell
rundll32.exe desk.cpl,InstallScreenSaver "C:\path\to\BettaByte.scr"
```

Configure its timeout and resume/lock behavior through Windows Screen Saver
Settings. Installation of the normal application does not silently register or
replace the selected screen saver. Moving or removing the registered SCR folder
can break its registration.

## Multiple monitors

By default `/s` opens one independent aquarium per connected monitor. Saved
`monitor-N` profiles are used when present; the other screens inherit main settings.
An explicit `--config`, `--preset` or `--profile` shares that appearance across
screens. The main process supervises companions and closes them on exit.

Use one continuous aquarium across monitors:

```powershell
.\BettaByte.scr /s --span
```

Or target only monitor 2:

```powershell
.\BettaByte.scr /s --monitor 2
```

A saved extended preference in the main settings also selects the continuous mode.
A change in monitor count ends the screen saver safely.

## Settings and preview

`/c` opens the ordinary settings panel:

```powershell
.\BettaByte.scr /c
```

Windows uses `/p <HWND>` to embed a preview into its settings window. The parent
must be valid, and closing it ends the preview. Users should not need to enter a
preview handle manually. `/c:HWND` and `/p:HWND` forms are also accepted.

Local tests covered native preview embedding, input exit, two-monitor placement,
and continuous desktop spanning. Interactive Windows Screen Saver Settings,
clean-machine registration and mixed display scaling remain release acceptance checks.

See [Installation](Installation) and [Troubleshooting](Troubleshooting).
