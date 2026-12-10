# Plants, turn curvature, and Mystery mode

## Controls

Open the menu with Esc. In **Swim**, **Mystery mode** enables repeated stops with
four to seven rapid rotations around the fish's vertical axis, combined with
two to four complete longitudinal barrel rolls. Yaw reaches 9 radians/second
(about 1.4 revolutions/second); rolls reach 8 radians/second. Each stop has a seeded
random location and independent rotation directions. The fish brakes before rotating, holds
its position during the spin, then swims toward the next stop. Switching the mode
off returns to ordinary steering without resetting position or snapping the roll;
the fish settles smoothly upright. Resizing
or changing the framing can cancel a spin to keep the fish inside its new bounds.

Normal turns now increase the traveling body wave and rear-body curvature. The
tail membrane lags the body during steering. Vertical destinations reach farther
into upper/lower bands, with a default vertical activity of 0.8. Existing saved
preferences are preserved. The head remains stable, and zero animation intensity
disables deformation while movement and Mystery rotations continue.

Click **Plants** at the upper right of the settings panel. Use **Add plant**,
select a specimen with the upper arrows, and choose its species with the next
pair of arrows. Position, size, and depth sliders affect that specimen only.
**Remove plant** removes the selected specimen. Up to 24 instances are allowed;
multiple instances of the same species are supported. **Show plants** hides
the collection without deleting it; **Leaf sway** controls sway.
**Save**, **Cancel**, and Restore apply to plants and Mystery mode as well.

No plants are added to an existing aquarium automatically. Positions describe
the plant's base in the camera's ordinary framing: x=0 left, x=1 right; y=0 top,
y=1 bottom. Size is a multiplier in a fixed reference view (0.2 to 2), independent
of fish variety, fish size, and Mystery framing. Depth ranges from farther
background (0) to nearer background (1). Placing a base near an edge may crop some
leaves. Plants remain in the scene when the color-inspection camera pans.

## Reference mapping

The supplied `waterplants.md` and its eight local images were inspected. Meshes
are original procedural geometry; reference photos are not runtime assets.

| Catalog entry / JSON ID | Visible form |
| --- | --- |
| Java Fern / `java-fern` | Rhizome with long, narrow, slightly rippled leaves |
| Anubias / `anubias` | Horizontal rhizome, petioles, broad rounded leaves and roots |
| Marimo Moss Ball / `marimo` | Rounded green algae form with irregular surface shading |
| Cryptocoryne / `cryptocoryne` | Bronze-green rosette with pronounced wavy leaf edges |
| Water Sprite / `water-sprite` | Branched stems with fine, divided leaflets |
| Betta Bulb / `betta-bulb` | Long rippled leaves and raised pad-like leaves |
| Sword Plant / `sword` | Broad lance-shaped leaves on a basal rosette |
| Vallisneria / `vallisneria` | Tall, narrow ribbon leaves |

Betta Bulb is a trade category in the supplied text, rather than a single species;
its illustration shows a banana-type bulb plant while the prose also describes
Aponogeton. The procedural form combines the described long leaves and pads.
Marimo is algae, retained under the supplied catalog name. These forms are visual
decorations: no plant growth, water chemistry, plant collisions, or fish resting
on leaves is simulated in this change.

## Data and rendering

`fish.mystery_mode` defaults to false. `plants` contains `enabled`, `sway`, and an
`items` array of `{species, x, y, size, depth}`. Unknown plant IDs and malformed
entries are skipped with a diagnostic; numeric ranges are clamped. The settings
schema remains version 1, and missing fields retain backward-compatible defaults.

Cached species meshes are independent of graphics APIs and bounded below 5,000
triangles each. Rendering applies gentle height-dependent sway and draws the
two-sided foliage into the same depth-tested 3D scene as the fish, before the ASCII
pass. No substrate or floor is added. This geometry budget is not a measured FPS
guarantee for a collection of 24 plants on every GPU.

Plant size previously changed when fish framing moved the camera. Placement now
compensates all three local vertex axes using the ratio between the current and
reference camera-to-plant distances. Scaling depth as well preserves perspective
for folded leaves; compensating only the root position or x/y dimensions would
still allow visible size/parallax changes. Stored plant settings are unchanged.
The inspection camera may still pan across the scene while editing fish colors.

Presets can be launched from the repository root:

```powershell
.\build\debug\bettabyte.exe --preset plants/showcase
.\build\debug\bettabyte.exe --preset mystery
```

## Verification

The behavior test checks eight geometry/ID mappings, finite vertices, geometry
budgets and stationary roots with sway disabled. Three seeded ten-minute Mystery
runs verify repeated travel/spin cycles, fixed spin centers, four to seven rapid
yaw revolutions, two to four complete rolls, bounded burst duration, smooth
orientation, upright completion, safe bounds, deterministic repetition, and
mid-roll cancellation. CPU projection tests cover all eight plant forms at
multiple sizes, depths, aspect ratios and camera distances. A real GPU regression
compares vegetation rendered at camera distances 7.3 and 15.5: the local run
changed 8 of 22,368 visible pixels, below the 2% rasterization tolerance.
Configuration tests cover plant round trips, old defaults, bad entries, ranges and
the 24-instance limit. Graphics input tests cover all species, placement, deletion,
Save/Cancel, and the Mystery toggle. Plant comparison and application captures are
in the project gallery. Linux and sanitizer execution were not performed locally.
