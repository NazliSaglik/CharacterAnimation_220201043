/*
 * Character Animation Term Project
 * Student ID: 220201043
 * Custom N8RO Character Controller (4-Phase Kinematic System)
 */

#include "arkheon/character/ICharacterController.h"
#include <cstring>
#include <cmath>
#include <vector>

namespace {
    constexpr double DEG_TO_RAD = 3.14159265358979323846 / 180.0;

    struct KF {
        double time;
        double val;
    };

    // Animasyon geçişlerini yumuşatmak için interpolasyon yardımcı fonksiyonu
    double interpKF(double t, const std::vector<KF>& keys) {
        if (keys.empty()) return 0.0;
        if (t <= keys.front().time) return keys.front().val;
        if (t >= keys.back().time) return keys.back().val;
        for (size_t i = 0; i < keys.size() - 1; ++i) {
            if (t >= keys[i].time && t < keys[i + 1].time) {
                double f = (t - keys[i].time) / (keys[i + 1].time - keys[i].time);
                return keys[i].val + f * (keys[i + 1].val - keys[i].val);
            }
        }
        return 0.0;
    }

    // Euler açılarını motorun beklediği Quaternion formatına çevirme
    arkheon_quat eulerToQuat(double pitch, double yaw, double roll) {
        double cy = std::cos(yaw * 0.5);
        double sy = std::sin(yaw * 0.5);
        double cp = std::cos(pitch * 0.5);
        double sp = std::sin(pitch * 0.5);
        double cr = std::cos(roll * 0.5);
        double sr = std::sin(roll * 0.5);

        arkheon_quat q;
        q.x = (float)(cy * sp * cr + sy * cp * sr);
        q.y = (float)(sy * cp * cr - cy * sp * sr);
        q.z = (float)(cy * cp * sr - sy * sp * cr);
        q.w = (float)(cy * cp * cr + sy * sp * sr);
        return q;
    }

    struct Controller {
        float seg_len[10] = { 0 };
    };

} // anonymous namespace

extern "C" {

    ARKHEON_CHAR_EXPORT uint32_t arkheon_character_sdk_version(void) {
        return ARKHEON_CHARACTER_SDK_VERSION;
    }

    // N8RO arayüzünde görünecek proje ID'miz
    ARKHEON_CHAR_EXPORT const char* arkheon_character_plugin_name(void) {
        return "Animation_Project_220201043";
    }

    // Motorun sekmeleri tanıması için gereken motion clip tanımları
    ARKHEON_CHAR_EXPORT void arkheon_character_get_motion_clips(
        void* /*h*/, int32_t out[3])
    {
        out[0] = 12; out[1] = 47; out[2] = 83;
    }

    ARKHEON_CHAR_EXPORT void* arkheon_character_create(const float segs[10]) {
        auto* c = new Controller();
        std::memcpy(c->seg_len, segs, sizeof(c->seg_len));
        return c;
    }

    ARKHEON_CHAR_EXPORT void arkheon_character_destroy(void* h) {
        delete static_cast<Controller*>(h);
    }

    ARKHEON_CHAR_EXPORT int32_t arkheon_character_tick(
        void* h,
        const arkheon_frame* frame,
        const arkheon_bone_state    /*in_bones*/[66],
        arkheon_bone_override       out_overrides[10],
        arkheon_vec3* out_root_translation_delta,
        arkheon_quat* out_root_rotation_delta,
        const arkheon_input_state* /*input*/,
        const arkheon_mission_goal* /*goal*/,
        const arkheon_env_api* /*env*/)
    {
        // N8RO'nun "must be arrays" hatasını engellemek için bellek hizalaması (Casting)
        auto* out_array = reinterpret_cast<arkheon_bone_override*>(out_overrides);

        double t = frame->simulation_time_s;

        // 4 saniyelik periyotlarla State Machine kontrolü
        int phase = ((int)(t / 4.0)) % 4;

        double hipZ_L = 0, hipZ_R = 0;
        double kneeZ_L = 0, kneeZ_R = 0;
        double ankleZ_L = 0, ankleZ_R = 0;
        double shoulderZ_L = 0, shoulderZ_R = 0;
        double elbowX = 20.0;

        // 4 Fazlı Hareket Döngüsü (Sağ ve Sol ekstremiteler için faz farkı ile)
        if (phase == 0) { // Durum 0: Yürüme (Walk)
            double waveL = std::sin(t * 5.0);
            double waveR = std::sin(t * 5.0 + 3.14159265); // PI kadar faz farkı
            hipZ_L = waveL * 30.0; kneeZ_L = waveL > 0 ? 0 : -45.0 * std::abs(waveL); ankleZ_L = waveL > 0 ? 0 : 15.0;
            hipZ_R = waveR * 30.0; kneeZ_R = waveR > 0 ? 0 : -45.0 * std::abs(waveR); ankleZ_R = waveR > 0 ? 0 : 15.0;
            shoulderZ_L = -waveL * 20.0; shoulderZ_R = -waveR * 20.0;
        }
        else if (phase == 1) { // Durum 1: Koşma (Run)
            double waveL = std::sin(t * 12.0);
            double waveR = std::sin(t * 12.0 + 3.14159265);
            hipZ_L = waveL * 45.0; kneeZ_L = waveL > 0 ? -10.0 : -70.0 * std::abs(waveL); ankleZ_L = waveL > 0 ? 0 : 25.0;
            hipZ_R = waveR * 45.0; kneeZ_R = waveR > 0 ? -10.0 : -70.0 * std::abs(waveR); ankleZ_R = waveR > 0 ? 0 : 25.0;
            shoulderZ_L = -waveL * 40.0; shoulderZ_R = -waveR * 40.0;
            elbowX = 45.0;
        }
        else if (phase == 2) { // Durum 2: Çömelme (Crouch)
            hipZ_L = 60.0; kneeZ_L = -90.0; ankleZ_L = -30.0; shoulderZ_L = 30.0;
            hipZ_R = 60.0; kneeZ_R = -90.0; ankleZ_R = -30.0; shoulderZ_R = 30.0;
            elbowX = 15.0;
        }
        else { // Durum 3: Durma (Stand)
            kneeZ_L = -5.0; kneeZ_R = -5.0;
        }

        // Dereceden radyana dönüşüm
        hipZ_L *= DEG_TO_RAD; hipZ_R *= DEG_TO_RAD;
        kneeZ_L *= DEG_TO_RAD; kneeZ_R *= DEG_TO_RAD;
        ankleZ_L *= DEG_TO_RAD; ankleZ_R *= DEG_TO_RAD;
        shoulderZ_L *= DEG_TO_RAD; shoulderZ_R *= DEG_TO_RAD;
        elbowX *= DEG_TO_RAD;

        // Hesaplanmış açıları kemiklere atama (Motor array yapısı bekliyor)
        for (int i = 0; i < 10; ++i) {
            out_array[i].apply = 1; // Override işlemini aktifleştir
        }

        out_array[0].local_rotation = eulerToQuat(0.0, -77.0 * DEG_TO_RAD, shoulderZ_L);
        out_array[1].local_rotation = eulerToQuat(0.0, 77.0 * DEG_TO_RAD, shoulderZ_R);

        out_array[2].local_rotation = eulerToQuat(elbowX, 0.0, 0.0);
        out_array[3].local_rotation = eulerToQuat(elbowX, 0.0, 0.0);

        out_array[4].local_rotation = eulerToQuat(0.0, 0.0, hipZ_L);
        out_array[5].local_rotation = eulerToQuat(0.0, 0.0, hipZ_R);

        out_array[6].local_rotation = eulerToQuat(0.0, 0.0, kneeZ_L);
        out_array[7].local_rotation = eulerToQuat(0.0, 0.0, kneeZ_R);

        out_array[8].local_rotation = eulerToQuat(0.0, 0.0, ankleZ_L);
        out_array[9].local_rotation = eulerToQuat(0.0, 0.0, ankleZ_R);

        // Kök düğümde öteleme veya döndürme yapmıyoruz (Kinematik simülasyon)
        if (out_root_translation_delta) {
            out_root_translation_delta->x = 0;
            out_root_translation_delta->y = 0;
            out_root_translation_delta->z = 0;
        }
        if (out_root_rotation_delta) {
            out_root_rotation_delta->x = 0;
            out_root_rotation_delta->y = 0;
            out_root_rotation_delta->z = 0;
            out_root_rotation_delta->w = 1;
        }

        return 0; // Tick başarılı
    }

} // extern "C"