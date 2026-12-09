# Non-functional requirements

- Native C++20 application; no JavaScript runtime or embedded browser.
- Simulation logic remains platform-independent and deterministic under a fixed seed.
- No full-frame GPU readback in the final ASCII pipeline.
- Initial optimization targets are 30 FPS normal mode, 60 FPS high-quality mode, 15 FPS power-saving mode, and under 100 MB memory where practical.
- Performance claims must be measured and documented; no fabricated benchmark results.
- Invalid or outdated local configuration must fail safely with defaults and diagnostics.
- Warnings, formatting, tests, and sanitizer support are part of the development workflow.
- Distribution artifacts must include applicable third-party notices and licensing information.
