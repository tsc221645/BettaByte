# BettaByte project specification

## Purpose

BettaByte is a lightweight, offline, native desktop aquarium simulation. It will render a genuine three-dimensional environment in real time and present that scene through a configurable GPU-based ASCII post-process.

## Scope

The primary species is *Betta splendens*, initially represented by one Halfmoon fish. The application targets Windows 10/11 and modern Linux distributions, with desktop mode first. Wallpaper and screensaver integration are separate platform deliverables and are not advertised until implemented and tested.

## Constraints

The core is C++20 with raylib, OpenGL 3.3 Core, GLSL, CMake, and local JSON configuration. The simulation must not depend on graphics APIs. The application must work offline after installation, use licensed or original assets, and avoid runtime browser, cloud, database, AI, or unnecessary engine dependencies.

## Phase 0 definition of done

The repository has documented requirements and architecture, reproducible CMake configuration, a minimal native window, a smoke test, and Windows/Linux CI configuration. No later-phase feature is claimed as complete.
