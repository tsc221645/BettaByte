# System architecture

```text
Application Core
  -> Simulation Engine -> Animation Engine
  -> Rendering Engine -> ASCII Rendering Engine -> Display
  -> Platform Integration
  -> Config / Diagnostics
```

The application core owns lifecycle, timing, input, and resources. The simulation owns fish, boundaries, steering, and procedural environments without graphics dependencies. Animation converts simulation state into procedural motion parameters. Rendering owns camera, models, lighting, and frame targets. The ASCII renderer consumes scene targets and performs the character-grid post-process on the GPU. Platform adapters are isolated by operating system.

Ownership is explicit and RAII-based. Allocation during the steady-state render loop should be avoided where practical. A complex ECS is intentionally deferred until profiling demonstrates a need.
