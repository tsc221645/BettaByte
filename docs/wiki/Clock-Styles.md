# Clock styles

Press **Esc > Clock**, then click **Style** to cycle through six faces.

| Face | Presentation |
| --- | --- |
| Digital ASCII | Large character-built digits, separate seconds and minute ticks |
| Compact | One text line with optional seconds and AM/PM |
| Seven segment | Digital segments built from ASCII characters |
| Analog ASCII | Character dial, hands and digital caption |
| Terminal relief | Slanted digits with depth strokes and full-size seconds |
| Pixel ASCII | Bright and dim cells forming a pixel-style face |

![Six clock faces](https://raw.githubusercontent.com/tsc221645/BettaByte/main/docs/gallery/clocks.png)

## Options

- Show or hide the clock.
- Select 12-hour or 24-hour time. AM/PM is hidden in 24-hour mode.
- Show seconds, AM/PM and an optional local weekday/date.
- Change scale, position, primary color and secondary color.
- Reserve swimming space so the fish stays clear of the clock area.

All faces use the local system time. Analog hands use a 12-hour dial; its caption
honors the selected time format. There is no separate time-zone selector or clock
synchronization service. The date uses English day and month names.

**Save** persists changes. **Cancel** or Esc restores the opening settings.

## Multiple displays and wallpaper

For a single extended aquarium, choose a left or right clock position to avoid
placing digits over the central bezel. Independent aquariums can use different
clock settings; turn the clock off in any profile where it is unwanted.

For Lively, save changes through the normal BettaByte application, then close and
reapply the wallpaper. See [Lively Wallpaper](Lively-Wallpaper).

Preset examples:

```powershell
.\bettabyte.exe --preset clocks/terminal
```

```powershell
.\bettabyte.exe --preset clocks/pixel
```
