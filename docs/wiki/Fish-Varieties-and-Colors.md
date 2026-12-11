# Fish varieties and colors

Open **Esc > Fish**. Variety controls the procedural anatomy; pattern and palette
control pigmentation independently. The selector represents one fish, not a tank
containing every variety at once.

## Available forms

| Form | Appearance |
| --- | --- |
| Halfmoon | Wide caudal fan with long dorsal and anal fins |
| Crowntail | Extended fin rays and reduced webbing |
| Plakat | Short fins and a rounded tail |
| Doubletail | Central tail cleft and a shorter, stouter body |
| Veiltail | Asymmetric trailing tail and anal fin |
| Elephant Ear | Halfmoon-based form with large paired pectoral fans |
| Alien | Hybrid-inspired slender body, short fins and outlined markings |
| Giant Plakat | Larger, thicker short-finned adult form |

These are domestic varieties and visual forms, not eight distinct biological
species. The separate **Elephant Ear** modifier adds enlarged pectorals to other
forms. Growth, breeding, genetics, illness and variety-specific temperament are
not simulated.

![Eight procedural forms](https://raw.githubusercontent.com/tsc221645/BettaByte/main/docs/gallery/varieties.png)

## Seventeen common-color palettes

Single-color choices: **Red, Orange, Yellow, Green, Turquoise, Blue, Steel, Black,
and White**. Near-black shading keeps Black visible on a dark background.

| Patterned palette | Appearance |
| --- | --- |
| Bicolor | Separate body and fin colors |
| Butterfly | Inner fin color with an outer accent band |
| Marble | Fixed high-contrast patches |
| Dalmatian | Solid body with scattered fin spots |
| Multicolor | Three pigment fields |
| Orchid | Dark base with accent rays |
| Dragon Scale | Pale metallic body plates and darker outlines |
| Pineapple | Yellow base with contrasting scale outlines |

Applying a palette keeps the selected anatomy, swimming, plants, clock and display
settings. Customize body, fins and accent with the visual picker. Manual edits
show the palette as **Custom**. Save persists the result; Cancel restores the
opening preview state.

![Common colors](https://raw.githubusercontent.com/tsc221645/BettaByte/main/docs/gallery/colors.png)

Colors are artistic approximations. Metallic shading is a simple lighting effect,
not physically modeled iridescence. Pigment fields are fixed to the fish rather
than changing randomly every frame; lifelong marble recoloring is not simulated.

Preset example, from the executable folder:

```powershell
.\bettabyte.exe --preset varieties/crowntail
```

```powershell
.\bettabyte.exe --preset colors/butterfly
```

See [Configuration and controls](Configuration-and-Controls) for saving and import/export.
