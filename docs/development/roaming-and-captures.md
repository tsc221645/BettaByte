# Wider roaming and project captures

The fish previously shortened many horizontal legs while changing height and
rested after every arrival. Screen roaming now blends local exploration with
opposite-side crossings. Two out of three destination selections can become
crossings, weighted by `fish.roaming` (default 0.9). Crossings retain their full
horizontal distance when changing height. Arrival rests are probabilistic rather
than mandatory; propulsion and turn acceleration remain bounded.

The arrival radius increased from 0.18 to 0.3 world units so the fish can continue
onto another leg before spending too long decelerating near a waypoint.
This remains procedural steering, without fluid dynamics or biological claims.

The deterministic 600-second test with seed 1337 and a seven-unit horizontal
envelope measured 1.95 units of travel range at roaming 0 and 5.70 at roaming 1.
At roaming 1, speed exceeded 0.1 world units/second for 27,938 of 36,000 steps
(about 78%). Tests also check smooth headings/velocities, safe bounds, independent
vertical exploration, configuration fallback, clamping, and persistence.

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

Windows Debug: five CTest executables passed, including UI and GPU appearance
tests. Release: three default CTest executables passed. Seven gallery PNGs were
generated and visually reviewed. C++ formatting and PowerShell syntax were checked.

An elevated-shell run timed out in the configuration test and encountered a
Windows loader error in the UI test. The same gallery script completed in the
ordinary development shell, with all five tests passing; the elevated-shell
failure is not diagnosed as a simulation failure. Linux and sanitizer validation
were not run locally for this change.
