# Simulation architecture

Simulation runs independently of raylib/OpenGL. A fixed timestep updates fish state, steering, boundaries, environment interactions, and seeded procedural placement. Fish state includes transform, velocity, colors, geometry parameters, personality, and behavior state.

Initial behavior states are Idle, Exploring, Swimming, Resting, SurfaceBreathing, Inspecting, AvoidingObstacle, and optional UserInteraction. Wander, seek, arrive, boundary avoidance, and obstacle avoidance use acceleration limits and interpolation to prevent abrupt motion. Simple collision proxies and vector-field currents are preferred over a full physics engine.
