# BettaByte gallery

These are actual native application renders. The first three images sample the
same seeded swimming simulation at different times; the fish is not manually
positioned. The application clock shows local wall time at capture.

## Aquarium

![ASCII Halfmoon with Butterfly colors at 12 simulated seconds](aquarium.png)

## One aquarium across two monitors

One native window and one simulation across a 3840x1080 desktop. The fish can cross
the center boundary between screens. Use F11 or the Display toggle to enter this mode.

![Continuous aquarium across two monitors](spanning.png)

## Swimming across the view

Same settings and seed, at 24 and 40 simulated seconds:

![Swimming at 24 seconds](swimming-24s.png)
![Swimming at 40 seconds](swimming-40s.png)

## Live settings

![Translucent native settings panel with a Crowntail betta](settings.png)

The native Display panel includes monitor selection and the Windows launcher for
independent aquariums. This panel capture uses a plain test background.

![Native Display panel with multi-monitor controls](monitors.png)

## Varieties, pigment patterns, and clocks

The following comparison sheets render fixed specimens using the same geometry
and GPU ASCII pipeline. They show alternatives, not multiple fish sharing a tank.
The clock sheet uses a fixed 22:08:35 comparison time on December 10, 2026.

![Eight procedural betta forms](varieties.png)
![Seventeen common-color palettes](colors.png)
![Six clock styles with optional dates](clocks.png)

## Reference-inspired clocks

Both new faces use ASCII characters. Terminal relief adds slanted digits and
beveled strokes; Pixel ASCII uses bright and dim character cells. These presets
include the optional date line:

![Terminal relief clock and swimming betta](clock-terminal.png)
![Pixel ASCII clock and swimming betta](clock-pixel.png)

## Plants and Mystery mode

Eight original procedural plant forms pass through the same GPU ASCII renderer.
The comparison sheet scales specimens to a common height; actual placements have
independent size, position and depth controls.

![Eight aquatic plant forms](plants.png)
![Placed water plants with a swimming betta](planted-aquarium.png)
![Mystery mode at a seeded simulation time](mystery.png)

![Quarter-turn poses around the fish's longitudinal axis](rolls.png)

Mystery mode alternates travel with four to seven rapid stationary yaw rotations
and two to four full barrel rolls. The roll sheet shows fixed comparison poses;
it is not a sequential animation recording. A still
illustrates a pose; fixed-center rotation and repeated relocation are checked by
the deterministic behavior test.

## Refreshing the gallery

From the repository root, with the application closed and an OpenGL display available:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\capture-gallery.ps1
```

This builds with optional graphics tests enabled, runs tests, and refreshes the thirteen
curated PNGs and `captures.json`. The manifest records the source revision, dirty
state, configuration, simulation times, seed, and image hashes. Review images before
committing them. Updating the gallery does not create a commit or push.

For an already-built configuration, use `-SkipBuild`; select `-Configuration release`
to capture from a Release build. Positions are reproducible for the same code,
settings, seed, and simulation time, but wall-clock text and GPU rasterization can differ.
The diagnostic capture mode advances the real fixed-step simulation before rendering
a still; it does not load prerecorded imagery or measure runtime performance.

During normal use, press F12 to save a PNG in `captures/`. Those personal captures
are ignored by Git. Only reviewed images in this curated gallery are versionable.
Run the refresh command after future visible changes to keep this page current;
no scheduled task or automatic publication is enabled.
