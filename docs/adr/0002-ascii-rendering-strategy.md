# ADR 0002: GPU-first ASCII rendering

Status: Accepted

## Context

The aquarium must remain a real-time 3D simulation while achieving a terminal-inspired appearance.

## Decision

Render the scene to an off-screen target and apply a fullscreen GLSL post-process that samples configurable cells and selects glyphs from a measured-coverage atlas. Do not read the full frame back to the CPU each frame.

## Alternatives considered

CPU character conversion was rejected because its bandwidth and synchronization costs conflict with continuous background execution. Pre-rendered animation and video were rejected because they do not satisfy the simulation requirement.

## Consequences

The renderer is efficient and resolution-independent, but glyph atlas quality, font licensing, and shader portability require explicit testing.
