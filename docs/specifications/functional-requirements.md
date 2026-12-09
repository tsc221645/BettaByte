# Functional requirements

## Phase 0

- The executable opens a native resizable window and closes on the platform's normal close action.
- The build supports Debug and Release configurations.
- CMake can fetch a pinned raylib version or use a compatible system installation.
- A local JSON preset establishes the versioned configuration direction.
- A command-line and configuration contract is reserved for later phases.

## Phase 1

- Render a live 3D demonstration scene to an off-screen framebuffer.
- Convert the scene to ASCII through a GLSL post-process without full-frame CPU readback.
- Select glyphs from a runtime-generated atlas using scene luminance.
- Support configurable internal render and character-grid dimensions in the renderer code.
- Provide basic orbit camera interaction through raylib.

## Later phases

The application will add a fixed-timestep simulation, autonomous fish behavior, GPU ASCII conversion, procedural environment generation, presets, customization, benchmark mode, and tested platform integrations. Requirements are detailed in the roadmap and architecture documents.
