/* lib/libs/nw4r_snd_snd_sound3dcalculator__80206010.c: CalcAngleAndDistance__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffPfPf. Belongs to lib/libs/nw4r_snd_snd_sound3dcalculator.c, kept apart because its declarations differ from its neighbours'. */
/* 80206010 size 0x11C guess: atan2 and distance */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

#include "wb/nw4r_vec3.h"
extern "C" {
double atan2(double y, double x);
f32 PSVECMag(const VEC3* vector);
}
/* Calculates the direction of a sound and its distance on the ground, both for the pan. position is seen from the
 * listener, distance is its length. The height counts only as far as it takes the sound nearer to the middle.
 * relativeDistance goes from 0 (at the listener) to 1 (at the edge of the interior and everywhere outside). */
extern "C" void CalcAngleAndDistance__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffPfPf(const math::VEC3& position, f32 distance, f32 interiorSize,
                                                                                            f32* angle, f32* relativeDistance) {
    VEC3 adjusted;
    if (0.0f == distance) {
        adjusted.z = 0.0f;
        adjusted.y = 0.0f;
        adjusted.x = 0.0f;
    } else {
        VEC3 onGround(position.x, 0.0f, position.z);
        f32 groundDistance = PSVECMag(&onGround);
        if (groundDistance > interiorSize) { /* pull it back to the edge of the interior */
            f32 scale = interiorSize / groundDistance;
            onGround.x *= scale;
            onGround.z *= scale;
        }
        groundDistance = PSVECMag(&onGround);
        adjusted.x = position.x * groundDistance / distance;
        adjusted.y = 0.0f;
        adjusted.z = position.z * groundDistance / distance;
    }
    *angle = (f32)atan2(adjusted.x, -adjusted.z); /* the listener looks along -z */
    *relativeDistance = PSVECMag(&adjusted) / interiorSize;
}
