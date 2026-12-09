# ADR 0003: Local settings and transactional preview

Status: Accepted for the initial customization increment.

## Context

Fish, movement, ASCII, and clock values were embedded in C++. The existing preset
was not loaded. Interactive customization must not restart simulation or lose a
working configuration when a file is malformed or a preview is cancelled.

## Decision

Use typed, graphics-independent settings with defaults and range/type validation.
Use nlohmann/json 3.11.3 (MIT, header-only, pinned through CMake FetchContent) for
parsing and serialization. Limit input files to 64 KiB. Save via a temporary file
beside the destination, then replace it using the platform's rename primitive.

The native raylib panel edits live settings. Opening it snapshots the settings;
Cancel/Esc restores them, Restore previews defaults, and Save persists them. A
failed save leaves the preview open and displays an error. Import and presets
preview values; Export writes only the selected exchange file. User settings live
outside the repository. The clock reads local wall time independently of simulation.

## Alternatives

A handwritten JSON parser adds parsing and escaping risks; a larger GUI toolkit
adds dependencies before the small settings panel requires them. A web interface
conflicts with the native application constraints. Automatic writes on every
slider movement prevent straightforward cancellation and increase file traffic.

## Consequences

One justified build dependency is added with its license installed for distribution.
The application remains offline. Malformed and unsupported files use defaults
with diagnostics; valid partial files retain defaults for omitted fields. Unknown
fields are ignored for starter-preset compatibility. No configuration file is
silently rewritten on launch or exit. Installed shader/preset lookup remains a
separate packaging task. The schema file documents the contract; runtime code
performs validation without adding a JSON Schema engine dependency.
