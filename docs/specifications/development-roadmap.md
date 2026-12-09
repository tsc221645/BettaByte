# Development roadmap

0. Foundation: repository, documentation, CMake, raylib, minimal window, CI. **Current; review required.**
1. ASCII engine: off-screen 3D scene, glyph atlas, GPU post-process, camera controls, initial benchmark. **Implemented increment: scene, atlas, shader, and camera smoke validation complete; benchmark reporting remains.**
2. First betta: Halfmoon geometry, procedural deformation, smooth swimming, boundaries. **Implemented increment: one deterministic fixed-timestep fish with smooth steering, boundary avoidance, animated fins, body, eyes, and tail primitives.**
3. Aquarium: plants, rocks, particles, bubbles, currents, obstacle avoidance, deterministic generation.
4. Customization: JSON schema, presets, controls, import/export, fish varieties.
5. Performance: profiling, quality profiles, power saving, measured benchmark report.
6. Platform integration: tested Windows screensaver and selected wallpaper/Linux adapters.
7. Distribution: clean Windows/Linux packages, licensing review, installation documentation.

Each phase must have a smallest functional increment, tests, a build, updated documentation, stated limitations, and owner review before the next phase begins.
