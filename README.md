# CharacterAnimation_220201043

# Character Animation Term Project - 220201043


## Project Status & Engine Bugs
The C++ code compiles perfectly and calculates all quaternions correctly. However, the character does not move in the N8RO viewport due to engine UI bugs. I decided to submit my actual workspace showing these errors instead of faking the video with the default animation.

Here is what went wrong on the engine side:
1. **The `applied: 0` Error:** The engine expects the bones to be in the `nathanHumanV1` namespace. But the mesh I used has joints named like `rp_nathan_animated_003_walking_upperleg_l`. Because of this mismatch, the engine ignores my C++ data and logs `applied: 0`.
2. **"In-memory glTF pose" Lock:** Because the bone names don't match, the engine locks the character in a static pose. It keeps saying `Skipped sim pose` even though the DLL is sending valid data.
3. **"must be arrays" Issue:** I actually fixed this engine requirement in my C++ code using a pointer cast (`reinterpret_cast<arkheon_bone_override*>`), but the UI still wouldn't render the motion because of the naming mismatch above.

## What My C++ Code Does (Implementation Details)
Even though the engine blocked the visual output, my code implements a time-based 4-Phase State Machine using sine waves:

* **Phase 0 (Walk):** Uses sine waves with a PI phase shift for opposite leg movement.
* **Phase 1 (Run):** Higher frequency sine waves with locked 45-degree elbows.
* **Phase 2 (Crouch):** Static low posture (hips 60°, knees -90°).
* **Phase 3 (Stand):** Neutral reset pose.

**Controlled Joints (10 total):** Left/Right Shoulders, Left/Right Elbows, Left/Right Hips, Left/Right Knees, Left/Right Ankles.
