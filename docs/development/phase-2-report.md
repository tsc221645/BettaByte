# Phase 2 implementation report

## Implemented

- Graphics-independent `Vec3` math and fish state model.
- One deterministic fish simulation with a fixed 60 Hz timestep.
- Seeded waypoint steering with bounded yaw/pitch and acceleration limits.
- Forward thrust with propulsion pulses, gliding, and resting periods.
- A position safety envelope for target overshoots.
- Original procedural Halfmoon-style geometry with body, eyes, gill outlines, mouth,
  caudal, dorsal, anal, pectoral, and pelvic fins.
- GPU ASCII presentation with pixel-coverage-sorted glyphs and improved blue visibility.
- A local-time ASCII clock with 12-hour digits, seconds, AM/PM, and minute ticks.

## Verification

- Debug build: passed.
- Unit tests: 1/1 passed.
- Same-seed simulation determinism test: passed.
- Boundary containment test: passed.
- Executable startup smoke check: passed.
- A 36,000-step simulation check covers containment, finite positions, heading and
  velocity continuity, normalized orientation, movement, and resting.
- Application-generated screenshots were inspected for visible fish and clock output.

## Limitations

- The fish is a stylized procedural triangle surface rather than an authored glTF asset.
- Geometry generation/deformation runs on the CPU; GPU deformation remains pending.
- Surface breathing, inspecting, and user interaction remain pending.
- Containment includes coordinate clamping; this does not prove natural avoidance near boundaries.
- Still screenshots do not validate animation quality or performance.
- Aquarium plants, rocks, particles, currents, obstacle proxies, and richer behavior are Phase 3 work.

See [implementation challenges](implementation-challenges.md) for debugging findings
and verification limitations.
