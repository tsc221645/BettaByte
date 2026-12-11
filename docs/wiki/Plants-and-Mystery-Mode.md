# Plants and Mystery mode

## Add plants

1. Press **Esc**, then click **Plants** at the panel's upper right.
2. Choose **Add plant**.
3. Select the instance and species with the arrow controls.
4. Adjust its position, size and depth.
5. Click **Save** to retain the collection.

Up to **24 plant instances** are supported, including repeated species. Remove
plant deletes only the selected instance. **Show plants** hides the collection
without deleting it; **Leaf sway** adjusts the animation.

| Plant | Procedural form |
| --- | --- |
| Java Fern | Long, narrow rippled leaves |
| Anubias | Broad rounded leaves on a rhizome |
| Marimo Moss Ball | Rounded algae form |
| Cryptocoryne | Bronze-green rosette with wavy edges |
| Water Sprite | Fine divided leaflets on branching stems |
| Betta Bulb | Long rippled leaves with raised pad-like leaves |
| Sword Plant | Broad lance-shaped basal leaves |
| Vallisneria | Tall ribbon leaves |

![Procedural aquatic plants](https://raw.githubusercontent.com/tsc221645/BettaByte/main/docs/gallery/plants.png)

Position describes the plant's base: x=0 is left, x=1 right; y=0 top, y=1 bottom.
Size ranges from 0.2 to 2. Depth ranges from farther background (0) to nearer
background (1). Leaves may be cropped when their base is close to an edge.
Changing the fish variety, size or Mystery framing does not change saved plant size.

Plants are visual decorations. There is no growth, water chemistry, plant collision,
or fish resting on leaves. Marimo is an algae form; Betta Bulb is a trade category.

## Natural swimming controls

Under **Swim**, increase **Screen roaming** to encourage longer journeys and
**Vertical movement** for more climbing and descending. Speed, activity and rest
duration also affect the result. Swimming combines steering, acceleration,
propulsion pulses, gliding and hovering; it is not a validated biological model.

## Mystery mode

Enable **Mystery mode** under Swim. The fish brakes at random stops, performs
four to seven rapid vertical-axis spins with two to four longitudinal barrel rolls,
then travels to another stop. Turning it off resumes ordinary swimming and
smoothly restores upright orientation without resetting position.

Resizing or changing framing may cancel a spin to keep the fish within its new
safe bounds. Animation intensity zero removes body/fin deformation but does not
stop movement or Mystery rotations. Save is needed to retain the toggle.

![Longitudinal roll poses](https://raw.githubusercontent.com/tsc221645/BettaByte/main/docs/gallery/rolls.png)

Try presets from the executable folder:

```powershell
.\bettabyte.exe --preset plants/showcase
```

```powershell
.\bettabyte.exe --preset mystery
```

Next: [Clock styles](Clock-Styles) or [Multiple monitors](Multiple-Monitors).
