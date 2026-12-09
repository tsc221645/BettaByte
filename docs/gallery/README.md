# BettaByte gallery

These are actual native application renders. The first three images sample the
same seeded swimming simulation at different times; the fish is not manually
positioned. The application clock shows local wall time at capture.

## Aquarium

![ASCII Halfmoon with Butterfly colors at 12 simulated seconds](aquarium.png)

## Swimming across the view

Same settings and seed, at 24 and 40 simulated seconds:

![Swimming at 24 seconds](swimming-24s.png)
![Swimming at 40 seconds](swimming-40s.png)

## Live settings

![Translucent native settings panel with a Crowntail betta](settings.png)

## Varieties, pigment patterns, and clocks

The following comparison sheets render fixed specimens using the same geometry
and GPU ASCII pipeline. They show alternatives, not multiple fish sharing a tank.
The clock sheet uses a fixed 22:08:35 comparison time.

![Eight procedural betta forms](varieties.png)
![Seventeen common-color palettes](colors.png)
![Four clock styles](clocks.png)

## Refreshing the gallery

From the repository root, with the application closed and an OpenGL display available:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\capture-gallery.ps1
```

This builds with optional graphics tests enabled, runs tests, and refreshes the seven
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
