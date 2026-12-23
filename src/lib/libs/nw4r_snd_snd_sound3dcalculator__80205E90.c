/* lib/libs/nw4r_snd_snd_sound3dcalculator__80205E90.c: CalcPanStereo__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffffPfPf. Belongs to lib/libs/nw4r_snd_snd_sound3dcalculator.c, kept apart because its declarations differ from its neighbours'. */
/* 80205E90 size 0x180 guess: pan helper */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

static const f32 PI = 3.1415927f;
extern "C" void CalcAngleAndDistance__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffPfPf(const math::VEC3& position, f32 distance, f32 interiorSize,
                                                                                            f32* angle, f32* relativeDistance);

/* Value at x of the straight line through the points (x1, y1) and (x2, y2). */
inline f32 SolveLinearFunction(f32 x, f32 x1, f32 x2, f32 y1, f32 y2) {
    if (x1 == x2) {
        return (y1 + y2) / 2.0f;
    }
    f32 width = x1 - x2;
    return x * (y1 - y2) / width + (x1 * y2 - x2 * y1) / width;
}
/* Pan for two speakers, -1 (left) to 1 (right). A sound beside the listener stays completely on its side; between the
 * two speakers, and in the same way behind the listener, it wanders from one side to the other. */
extern "C" void CalcPanStereo__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffffPfPf(const math::VEC3& position, f32 interiorSize, f32 distance, f32 panRange,
                                                                                         f32 speakerAngle, f32* pan, f32* surroundPan) {
    f32 angle;            /* 0 is straight ahead, negative is left */
    f32 relativeDistance; /* 1 at the edge of the interior */
    CalcAngleAndDistance__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffPfPf(position, distance, interiorSize, &angle, &relativeDistance);

    f32 leftRight;
    const f32 rearLeft = -PI + speakerAngle;
    const f32 frontLeft = -speakerAngle;
    const f32 frontRight = speakerAngle;
    const f32 rearRight = PI - speakerAngle;

    if (angle < rearLeft) {
        leftRight = SolveLinearFunction(angle, -PI, rearLeft, 0.0f, -1.0f);
    } else if (angle < frontLeft) {
        leftRight = -1.0f;
    } else if (angle < frontRight) {
        leftRight = SolveLinearFunction(angle, frontLeft, frontRight, -1.0f, 1.0f);
    } else if (angle < rearRight) {
        leftRight = 1.0f;
    } else {
        leftRight = SolveLinearFunction(angle, rearRight, PI, 1.0f, 0.0f);
    }

    leftRight *= panRange;
    *pan = leftRight * relativeDistance; /* a sound close to the listener is heard from the middle */
    *surroundPan = 0.0f;
}
