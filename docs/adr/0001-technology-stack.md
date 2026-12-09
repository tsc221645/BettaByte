# ADR 0001: Technology stack

Status: Accepted

## Context

BettaByte needs a small native cross-platform window and OpenGL access without a full game engine.

## Decision

Use C++20, raylib, OpenGL 3.3 Core, GLSL, CMake, and JSON configuration. Pin raylib to 5.5 in FetchContent while allowing a compatible system installation.

## Alternatives considered

SDL plus a separate OpenGL layer, GLFW, and full game engines were considered. They either add more integration work or more runtime/framework surface than this project needs.

## Consequences

The application stays native and lightweight, but platform-specific integration and some asset tooling remain project responsibilities.
