# ASCII fish presentation

The default view now renders only the procedural 3D betta against black, through the GPU ASCII pass. The character grid is 256 by 120 cells, with a separate 960 by 540 scene target. Glyph masks have no solid-color fill underneath them. Original bitmap glyphs are sorted by measured pixel coverage at initialization.

Swimming uses seeded waypoints, bounded yaw and pitch rates, forward thrust, acceleration limits, propulsion pulses, gliding, and short hover periods. Body deformation follows swimming phase and speed; fin membranes retain slower independent ripples while hovering. This is a stylized approximation, not a validated biological model. Geometry deformation currently runs on the CPU.

Validation: Debug build and CTest passed. The simulation test runs 36,000 fixed steps (ten simulated minutes), checking finite positions, containment, heading continuity, velocity continuity, normalized orientation, and occurrence of movement and resting. The application capture hook was used to inspect the actual ASCII output. A still capture validates appearance, not the subjective naturalness of the animation.

Run from the repository root. Set BETTABYTE_CAPTURE to a PNG filename for a one-shot capture after thirty frames; leave it unset for continuous animation. The reference images guide the dense colored-character style; their detailed anatomy and shading are not yet matched exactly.
