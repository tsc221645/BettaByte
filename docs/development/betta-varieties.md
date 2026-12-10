# Betta forms and common colors

## Reference analysis

The owner supplied `bettaspecies.md` and seven local images, all inspected during
implementation. The document calls these species, but the application uses
**varieties/forms** for the domestic fin/body shapes and identifies Alien as a
hybrid-inspired form. This selector still represents one fish in the aquarium.

| Reference | Form | Procedural interpretation |
| --- | --- | --- |
| image.png | Halfmoon | Wide 180-degree caudal fan with extended dorsal/anal membranes |
| image-1.png | Crowntail | Deeply reduced webbing and extended rays in all three median fins |
| image-2.png | Plakat | Short rounded tail, short dorsal/anal fins, longer paired pelvic fins |
| image-3.png | Doubletail | Visible central caudal cleft, shorter/stouter body, broad dorsal/anal fins |
| image-4.png | Veiltail | Asymmetric drooping tail, narrower dorsal, trailing anal edge |
| image-5.png | Elephant Ear | Enlarged paired pectoral fans behind the gills |
| image-6.png | Alien | Slender body, smaller head, short fins with dark bars and outlined scales |
| Plakat text | Giant Plakat | Short-finned form with thicker, larger body proportions |

The Elephant Ear selector is a Halfmoon-based convenience form. The separate
Elephant Ear toggle can add large pectorals to any other form. Doubletail/Plakat/
Crowntail cross-combinations are not separately modeled. Giant Plakat represents
a static adult shape; lifelong growth is not simulated. No temperament or
aggression claim is encoded by variety. Medical conditions mentioned in the
reference, such as diamond eye, are not simulated.

The references guide original procedural geometry only. No reference photograph
is copied into a texture or included in installation output. The local source
document and images have not been edited, relocated, or committed by this task.

## Common colors and patterns

The nine single-color presets are Red, Orange, Yellow, Green, Turquoise, Blue,
Steel, Black, and White. They assign the same base pigment to body and fins,
with shading for volume. Black uses a near-black pigment so it remains visible
against the black background. RGB values are artistic approximations of the
document's color descriptions, not scientifically calibrated measurements.

Eight additional presets implement the described patterns:

| Preset | Pigment behavior |
| --- | --- |
| Bicolor | Separate body and fin colors |
| Butterfly | Hard boundary between inner fin color and outer accent band |
| Marble | Deterministic, high-contrast patches across body and fins |
| Dalmatian | Solid body; scattered spots only on fins |
| Multicolor | Three distinct pigment fields distributed across body and fins |
| Orchid | Dark base with accent rays between dark fin rays |
| Dragon Scale | Pale metallic plate-like body areas with dark scale boundaries |
| Pineapple | Yellow base with contrasting scale outlines and thin fin edging |

Pigment fields are fixed in local body/fin coordinates and do not flicker or change
as animation advances. Juvenile/adult marble recoloring is not simulated. Alien
retains dark fin banding and scale outlines regardless of the selected palette.
Metallic intensity controls a simple directional highlight approximation; this
is not a physically based iridescence or translucency model. Membranes remain opaque.

Manual body/fin/accent overrides remain independent, even with a solid pigment
field; matching body/fin values gives the single-color appearance. Pattern intensity
is the existing scale-shading control, not an animation or genetic parameter.

## Controls and files

Open Esc > Fish. Use the arrows beside Variety, Pattern, and Palette to browse.
Palette applies the actual pigment pattern, body/fin/accent colors, and metallic
intensity while leaving fish geometry, size, animation, clock, and background alone.
Use the visual color pickers to customize the result. Save/Cancel/Restore and
import/export retain the same preview semantics as the other settings.

Configuration fields are:

```json
{
  "schema_version": 1,
  "fish": {
    "variety": "crowntail",
    "elephant_ears": false,
    "color_pattern": "butterfly",
    "body_color": "#3376E1",
    "fin_color": "#2B59CF",
    "accent_color": "#F1EEE6",
    "metallic": 0.45
  }
}
```

Eight variety examples are in `presets/varieties/`, and 17 palette examples are
in `presets/colors/`. These are complete *partial configurations*: loading one
through the CLI/import path fills omitted sections with defaults. The panel's
Palette control, in contrast, applies pigment changes to the current fish only.

```powershell
.\build\debug\bettabyte.exe --preset varieties/crowntail
.\build\debug\bettabyte.exe --preset colors/pineapple
```

Schema version remains 1 because these are optional additive fields. Missing IDs
use Halfmoon/Bicolor; unknown IDs or incorrect types produce repair diagnostics.
Custom colors do not pretend to be a named preset: matching is checked against the
actual pattern, colors, and highlight intensity.

## Architecture and validation

`src/fish/variety.*` defines stable IDs, proportion profiles, local fin coordinates,
and conservative view envelopes. `src/fish/color_presets.*` defines palettes and
deterministic pigment fields without depending on graphics APIs. The renderer
orients and deforms these surfaces and applies ASCII conversion as before.
Camera fitting accounts for form-specific tails, pectoral extent, depth, requested
size, viewport aspect, and the optional clock strip. Large combinations can zoom
the view out to keep the complete fish visible.

Tests cover ID/persistence round trips, old configuration compatibility, invalid
ID recovery, characteristic fin geometry, finite coordinates, envelope bounds,
pigment determinism/ranges, butterfly bands, fin-only Dalmatian spots, all JSON
examples, and palette application without anatomy changes. Optional display tests
exercise the selectors and Save/Cancel, and export the actual ASCII variety and
color galleries for inspection. Gallery tests detect empty output, not exact
pixel regression. The reference anatomy and patterns remain stylized at ASCII
resolution; they are not validated biological models.

Local verification for this increment: Windows/MinGW Debug build and 5/5 CTest
groups passed, including optional settings interaction and ASCII render galleries.
Release build and 3/3 default groups passed. Both generated galleries were viewed.
Clang-format 18, JSON syntax checks for the schema and 31 presets, and
`git diff --check` passed. Linux, remote CI, sanitizers, exact pixel regressions,
and performance measurements have not been run for these changes.
