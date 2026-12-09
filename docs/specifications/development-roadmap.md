# Development roadmap

0. Foundation: repository, documentation, CMake, raylib, minimal window, CI. **Foundation implemented.**
1. ASCII engine: off-screen 3D scene, glyph atlas, GPU post-process, camera controls, initial benchmark. **Implemented increment: scene, atlas, shader, and camera smoke validation complete; benchmark reporting remains.**
2. First betta: Halfmoon geometry, procedural deformation, smooth swimming, boundaries. **Implemented increment: procedural betta anatomy, CPU fin/body deformation, variable seeded steering, camera-derived bounds, and smaller default size. Further visual refinement and GPU deformation remain.**
3. Aquarium: plants, rocks, particles, bubbles, currents, obstacle avoidance, deterministic generation.
4. Customization: JSON schema, presets, controls, import/export, fish varieties. **Implemented increments: validated local JSON, live native panel, fish/clock/ASCII/display controls, six style presets, import/export, eight procedural betta forms, and 17 common-color presets. Environment controls and further visual refinement remain.**
5. Performance: profiling, quality profiles, power saving, measured benchmark report.
6. Platform integration: tested Windows screensaver and selected wallpaper/Linux adapters.
7. Distribution: clean Windows/Linux packages, licensing review, installation documentation.

Each phase must have a smallest functional increment, tests, a build, updated documentation, stated limitations, and owner review before the next phase begins.
