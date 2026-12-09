# Menu visibility and vertical swimming

The owner reported that a fish moving behind the nearly opaque panel was hard to
see while adjusting colors. The default menu opacity is now 55%, adjustable in
Pantalla and saved to version-1 JSON as `display.menu_opacity`. Control backgrounds
also blend with the scene, and the color picker opens inside the panel. Text,
swatches, and the HSV gradients retain clarity; in particular, the picker gradients
are deliberately opaque so their colors stay accurate. The interaction test checks
actual alpha compositing over a known underlay and cancellation of the opacity preview.

While a color dialog is open, an inspection camera follows the actual simulated
fish into the free area left of the panel, fitting it to that area on narrow
windows. Camera pan returns smoothly when the dialog closes. Fish coordinates,
behavior, and fin animation continue unchanged; this is a camera adjustment, not
a repositioned or prerecorded preview fish. The HSV square can therefore remain
opaque without concealing the fish being styled.

Vertical travel was constrained both by the target distribution and by a fixed
0.65-world-unit avoidance margin on every axis. That margin consumed much of the
shorter vertical corridor, pushing fish back toward the center prematurely. The
margin now scales with each axis (12% of its span, capped at 0.5 world units).

`fish.vertical_activity` controls the probability of choosing an opposite height
band. These trips use shorter horizontal legs; level exploration and rest periods
remain part of the motion. Arrival slows propulsion, yaw and pitch rates have
acceleration limits, and rest pitch settles toward level. The maximum swimming
pitch is shared with geometry/view-envelope calculations. Analytic fin projections
replace an overly conservative height-plus-length bound, and camera fitting leaves
a minimum vertical travel corridor when a large fish or clock would otherwise
consume it. This is still stylized steering rather than a biological model.

Tests compare low/high vertical exploration with the same seed, verify stronger
height coverage, containment, heading continuity, maximum pitch, configuration
round trips, fin projections at maximum pitch, opacity preview cancellation, and
picker interactions at its new position. Generated test captures check visibility
and controls, not the subjective naturalness of an animation over time.

Local validation: the five Debug test groups and three Release groups passed.
The seeded vertical-travel comparison covers a calm and active setting after a
settling period. Fin-envelope checks include both maximum upward and downward
pitch. JSON round trips include opacity and vertical activity. Linux/remote CI,
sanitizers, and extended subjective animation review remain unexecuted for this
increment. An already-running Debug executable prevented replacement during the
initial build; the independently built Release executable was available meanwhile.
