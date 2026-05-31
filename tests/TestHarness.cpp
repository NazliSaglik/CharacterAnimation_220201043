#include "../include/arkheon/character/ICharacterController.h"
#include <cstdio>
#include <cmath>

int main() {
    std::printf("SDK version = 0x%08x\n", arkheon_character_sdk_version());
    std::printf("Initializing Student 220201043 Test Harness...\n");

    float segs[10] = { 0.0f };
    void* h = arkheon_character_create(segs);
    if (!h) { std::printf("FAIL: create\n"); return 1; }

    arkheon_bone_state bones[66] = {};
    for (auto& b : bones) b.local_rotation = { 0,0,0,1 };

    arkheon_frame frame = {};
    frame.delta_time_s = 0.02;

    for (uint64_t i = 0; i < 1000; ++i) {
        frame.simulation_time_s = i * 0.02;
        frame.frame_number = i;
        arkheon_bone_override out[10] = {};
        arkheon_vec3 dt = { 0,0,0 };
        arkheon_quat dr = { 0,0,0,1 };

        int rc = arkheon_character_tick(h, &frame, bones, out, &dt, &dr, nullptr, nullptr, nullptr);
        if (rc != 0) { std::printf("FAIL: tick %llu rc=%d\n", i, rc); return 1; }

        for (auto& o : out) {
            float n2 = o.local_rotation.x * o.local_rotation.x + o.local_rotation.y * o.local_rotation.y +
                o.local_rotation.z * o.local_rotation.z + o.local_rotation.w * o.local_rotation.w;
            if (!std::isfinite(n2) || n2 < 0.5f || n2 > 1.5f) {
                std::printf("FAIL: bad quaternion at tick %llu\n", i); return 1;
            }
        }
    }
    arkheon_character_destroy(h);
    std::printf("PASS: 1000 ticks, all quaternions finite & unit-ish\n");
    return 0;
}