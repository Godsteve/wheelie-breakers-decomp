/* lib/libs/nw4r_snd_snd_sound3dcalculator__80205B54.c: CalcPanDpl2__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffffffPfPf. Belongs to lib/libs/nw4r_snd_snd_sound3dcalculator.c, kept apart because its declarations differ from its neighbours'. */
/* 80205B54 size 0x33C guess: pan helper */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

static const f32 PI = 3.1415927f;
extern "C" {
double cos(double angle);
void CalcAngleAndDistance__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffPfPf(const math::VEC3& position, f32 distance, f32 interiorSize, f32* angle,
                                                                                f32* relativeDistance);
}
inline f32 CosF(f32 angle) { return (f32)cos(angle); }

/* Value at x of the straight line through the points (x1, y1) and (x2, y2). */
inline f32 SolveLinearFunction(f32 x, f32 x1, f32 x2, f32 y1, f32 y2) {
    if (x1 == x2) {
        return (y1 + y2) / 2.0f;
    }
    f32 width = x1 - x2;
    return x * (y1 - y2) / width + (x1 * y2 - x2 * y1) / width;
}
/* Pan for surround speakers. The listener stands in a square; pan is the place from left (-1) to right (1) and
 * surroundPan the place from front to rear. The circle around the listener is cut at the four speakers and at the
 * exact left and right. In each of the seven pieces the sound moves along one side of the square. */
extern "C" void CalcPanDpl2__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffffffPfPf(const math::VEC3& position, f32 interiorSize, f32 distance, f32 panRange,
                                                                                         f32 frontAngle, f32 rearAngle, f32 initPan, f32* pan, f32* surroundPan) {
    f32 angle;            /* 0 is straight ahead, negative is left */
    f32 relativeDistance; /* 1 at the edge of the interior */
    CalcAngleAndDistance__Q34nw4r3snd17Sound3DCalculatorFRCQ34nw4r4math4VEC3ffPfPf(position, distance, interiorSize, &angle, &relativeDistance);

    f32 leftRight;
    f32 frontRear;
    const f32 rearLeft = -rearAngle;
    const f32 frontLeft = -frontAngle;
    const f32 frontRight = frontAngle;
    const f32 rearRight = rearAngle;

    if (angle < rearLeft) { /* from the exact rear to the left rear speaker */
        leftRight = SolveLinearFunction(angle, -PI, rearLeft, 0.0f, -1.0f);
        frontRear = 1.0f;
    } else if (angle < -PI / 2) {
        leftRight = -1.0f;
        frontRear = SolveLinearFunction(angle, rearLeft, -PI / 2, 1.0f, 0.0f);
    } else if (angle < frontLeft) {
        leftRight = -1.0f;
        frontRear = SolveLinearFunction(angle, -PI / 2, frontLeft, 0.0f, -1.0f);
    } else if (angle < frontRight) { /* between the front speakers */
        leftRight = SolveLinearFunction(angle, frontLeft, frontRight, -1.0f, 1.0f);
        frontRear = -1.0f;
    } else if (angle < PI / 2) {
        leftRight = 1.0f;
        frontRear = SolveLinearFunction(angle, frontRight, PI / 2, -1.0f, 0.0f);
    } else if (angle < rearRight) {
        leftRight = 1.0f;
        frontRear = SolveLinearFunction(angle, PI / 2, rearRight, 0.0f, 1.0f);
    } else {
        leftRight = SolveLinearFunction(angle, rearRight, PI, 1.0f, 0.0f);
        frontRear = 1.0f;
    }

    /* where the middle between the speakers lies: a sound close to the listener is moved there */
    f32 middle = (CosF(frontAngle) + CosF(rearAngle)) / 2.0f;
    f32 rearShare = middle / (middle + -CosF(rearAngle));

    leftRight *= panRange;
    frontRear *= panRange;
    *pan = leftRight * relativeDistance;
    *surroundPan = initPan + (1.0f + (frontRear * relativeDistance + rearShare * (1.0f - relativeDistance)));
}
