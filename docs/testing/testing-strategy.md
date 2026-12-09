# Testing strategy

Pure simulation and configuration code will receive deterministic unit tests for vectors, steering, state transitions, boundaries, seeded generation, parsing, and validation. Integration tests will cover initialization and resource lifecycle. Rendering smoke tests and screenshot comparisons will be added when a headless graphics path is available; CI limitations will be documented rather than hidden.

Phase 0 includes a version smoke test and a CMake build/test path on Windows and Linux.
