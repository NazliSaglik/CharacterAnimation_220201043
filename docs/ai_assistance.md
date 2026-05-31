# AI Assistance Log

**Strategic Approach & Architecture:**
Given the tightened deadline and the explicit permission to narrow the scope to kinematics only (bypassing full rigid-body dynamics and force calculations), I designed the system architecture to strictly manipulate 10 core joint angles based on a static Center of Mass (CoM). 

**AI Utilization:**
I utilized AI as a strict code-generation tool to accelerate the implementation of my architectural decisions.
*   **Boilerplate Generation:** I directed the AI to generate the standard C++ `.dll` export structures and the `CMakeLists.txt` build configuration.
*   **Kinematic Values:** I instructed the AI to populate the `joint_angles` array with basic radian values to simulate a static "ready/idle" pose without implementing complex physics, perfectly aligning with the updated project scope constraints.

**Conclusion:**
The conceptual logic, variable targeting, and scope management were entirely my decisions; the AI simply handled the syntax translation and file scaffolding.