# Wider roaming and project captures

The fish previously shortened many horizontal legs while changing height and
rested after every arrival. Screen roaming now blends local exploration with
opposite-side crossings. Two out of three destination selections can become
crossings, weighted by `fish.roaming` (default 0.9). Crossings retain their full
horizontal distance when changing height. Arrival rests are probabilistic rather
than mandatory; propulsion and turn acceleration remain bounded.

Crossing destinations reach the outer 4-14% and 86-96% horizontal bands. Height
changes target the outer 2-12% and 88-98% bands. The arrival radius now increases
with speed (0.45 + speed * 0.25 world units), so the fish continues onto another
leg before spending too long decelerating near a waypoint. Wall anticipation also
scales with speed to leave enough space for a turn, while turns retain forward
motion instead of nearly stopping.
This remains procedural steering, without fluid dynamics or biological claims.

The deterministic 600-second test with seed 1337 and a seven-unit horizontal
envelope measured 2.32 units of travel range at roaming 0 and 6.13 at roaming 1.
At roaming 1, speed exceeded 0.1 world units/second for 34,787 of 36,000 steps
(about 97%). Three 120-second runs (seeds 42, 1337, 9876) each visited all twelve
cells in a 4-by-3 grid of the center-position envelope; the regression requires
at least eight cells per seed. This measures simulation coverage, not fish-pixel
coverage of the entire window or a promise of identical paths on every platform.
Tests also check smooth headings/velocities, safe bounds, independent
vertical exploration, configuration fallback, clamping, and persistence.

## Animation and clock integration

Smoothed propulsion effort drives tail frequency and amplitude. The body carries
a restrained traveling wave toward the tail; tail and ribbon membranes have
delayed motion toward their free edges. Steering adds gradual body bending and
up to four degrees of banking. Pectorals retain a separate hover beat. Animation
intensity zero freezes deformation while the simulation continues to move.

The clock has six stable numeric style IDs: the original four plus Terminal relief
(4) and Pixel ASCII (5). Both new faces are character-built, inspired by the supplied
terminal and pixel examples without importing third-party fonts or artwork. Every
face supports an optional local date. Shared grid metrics include date/seconds
in layout bounds, preserving reserved swimming space. Tests cover style cycling,
date Save/Cancel, old settings defaults, and positions at minimum/maximum scales.

## Capturing the real renderer

F12 exports the application framebuffer into ignored `captures/`. Diagnostic
arguments select a preset, seed, simulation time, and output PNG; they advance
the actual fixed-step simulation before rendering a still. Clock text uses local
wall time. Closing the window early or failing to export returns a failure code.

Raylib's `TakeScreenshot` strips directory components, so exporting an image from
`LoadImageFromScreen` is necessary to honor the destination path. Comparison
sheets come from graphics tests using offscreen targets, avoiding empty captures
from hidden windows. No reference photographs or desktop imagery are used.

`scripts/capture-gallery.ps1` runs checks, captures into `build/gallery-staging`,
then copies completed outputs into `docs/gallery/`. It records source revision,
dirty state, capture settings, and SHA-256 hashes. Review images before committing;
refreshes are explicit and do not publish or create commits.

## Local verification

Windows Debug: six CTest executables passed, including UI and GPU appearance
tests. Release: four default CTest executables passed. Thirteen gallery PNGs were
generated and visually reviewed. C++ formatting and PowerShell syntax were checked.

An elevated-shell run timed out in the configuration test and encountered a
Windows loader error in the UI test. The same gallery script completed in the
ordinary development shell, with all five tests passing; the elevated-shell
failure is not diagnosed as a simulation failure. Linux and sanitizer validation
were not run locally for this change.
