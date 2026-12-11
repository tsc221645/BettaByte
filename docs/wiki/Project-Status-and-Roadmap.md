# Project status and roadmap

Last reviewed: **December 11, 2026**. Development version: **0.1.0**.

BettaByte is pre-1.0 software. The Windows distribution, wallpaper and multi-monitor
work is merged into `main`; the first public binary release has not been published
as of this review. Local packages and the Windows packaging workflow are available.
Consult [Releases](https://github.com/tsc221645/BettaByte/releases) for subsequent publications.

## Available now

- One procedural 3D betta rendered through a GPU ASCII pass.
- Seeded swimming, body/fin deformation, roaming, vertical movement, and Mystery spins/rolls.
- Eight fish varieties/forms, seventeen common-color palettes, and visual color picking.
- Eight aquatic plant forms with per-instance placement, size/depth and sway.
- Six clocks with optional seconds, AM/PM and local date.
- Saved JSON settings, named profiles, presets, import/export and native settings previews.
- Monitor selection, independent per-monitor aquariums and one continuous extended aquarium.
- Windows GUI application, SCR modes, and a Lively application-wallpaper archive.
- Windows installer/portable packaging, branding, checksums, community policies and release guidance.

## Phase view

| Phase | Current implementation | Remaining work |
| --- | --- | --- |
| 0. Foundation | CMake, native window, architecture documents and Windows/Linux CI | Ongoing maintenance |
| 1. ASCII engine | Off-screen scene, custom glyph atlas, shader conversion and native render checks | Reproducible benchmark reporting |
| 2. First betta | Procedural anatomy, CPU deformation, seeded steering and view-derived bounds | Further visual refinement and evaluated GPU deformation |
| 3. Aquarium | Eight plant forms and controllable sway | Broader environment work: particles, bubbles, currents, rocks and obstacle behavior |
| 4. Customization | Live settings, JSON validation, profiles, varieties, palettes and clocks | Further usability and environment controls |
| 5. Performance | FPS/render-resolution controls, wallpaper frame cap and minimized pause | Profiling, measured budgets, quality/power profiles and benchmark reports |
| 6. Platform integration | Windows SCR/preview, Lively mode and multi-monitor windows; maintainer-confirmed Lively workflow | Broader host/display coverage and selected Linux adapters |
| 7. Distribution | Local Windows packages and CI artifact generation | First published release, clean-machine acceptance, signing strategy and update planning |

The roadmap describes work areas, not promised dates or a claim that every phase
has passed all acceptance criteria.

## Validation completed

For the wallpaper/distribution increment, local Windows Debug and Release tests,
Linux ASan/UBSan tests, static analysis and secret scanning were completed.
The merged PR's Windows, Ubuntu, quality and sanitizer checks passed. Two 1920x1080
monitors were exercised for independent placement, screen saver exit/cleanup and
a single 3840x1080 extended canvas with repeated F11 transitions.

On December 11, 2026, the maintainer reported successful application installation,
Lively wallpaper import, configuration, and reapplication on their existing Windows
computer. This confirms the user workflow on that setup; it does not establish
clean-machine, uninstall, or mixed-display coverage, nor identify the exact package build.

The advisory review found two matches in raylib 5.5's external font code. Bundled
release builds exclude the unused affected features; the upstream base version
has not been upgraded. See the
[review and limits](https://github.com/tsc221645/BettaByte/blob/main/docs/development/security-review.md).

## Before a public release

1. Expand Lively validation to other environments and host pause behavior.
2. Test mixed DPI/resolutions, alternate layouts and monitor unplug/reconnect.
3. Check interactive Windows Screen Saver Settings and clean-machine registration.
4. Verify installer installation/removal and portable startup on a clean Windows machine.
5. Review package contents, hashes, release notes and the intended signing/publication process.

## Current boundaries

No breeding, lifelong growth, genetics, fish illness or validated biological behavior
is simulated. Plants do not grow or participate in collision/water chemistry.
There are no automatic updates, Lively Customize Wallpaper controls, live wallpaper
settings reload, or packaged Linux wallpaper adapter. Packages are unsigned.

Keep progress and acceptance results here as new work lands; keep the README
focused on what the project is and how to use it.
