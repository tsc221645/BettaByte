# Rendering pipeline

1. Advance the simulation with a fixed timestep.
2. Update procedural animation parameters.
3. Render the 3D aquarium to an off-screen color/depth target.
4. Run a fullscreen GLSL ASCII pass using a configurable character grid and glyph atlas.
5. Compute cell luminance, choose a measured-coverage glyph, preserve or map color, and apply optional CRT effects.
6. Present the result at the display resolution.

The final design keeps scene conversion on the GPU and avoids complete-frame CPU readback. Internal render resolution and character dimensions are independent of display resolution. Glyph licensing and Unicode atlas coverage must be verified before shipping those character sets.
