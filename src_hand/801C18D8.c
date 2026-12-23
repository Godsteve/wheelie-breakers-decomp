#include "wb/lib_r4f.h"

/* seconds of a number of ticks */
#define SECONDS(ticks) (0.005f * (u32) (ticks))

/* Two-part vector maths as macros. SCALE has its result as value, so it can stand inside ADD.
   ADD names its last argument twice and therefore runs such a SCALE twice, which is wasteful
   but harmless; the compiled game really does it. */
#define SCALE(out, in, f) ((out)->x = (in)->x * (f), (out)->y = (in)->y * (f), (out))
#define ADD(out, a, b) ((out)->x = (a)->x + (b)->x, (out)->y = (a)->y + (b)->y)

/* Moves a scrolling texture coordinate on by some ticks. Each quantity changes the one below it:
   the jerk the acceleration, that the velocity, and the velocity the coordinate itself. */
void BpcUvCurve_UpdateMotion(BpcTrack *self, s32 ticks) {
    f32 seconds = SECONDS(ticks);
    BpcVec4 step;

    ADD(&self->acceleration, &self->acceleration, SCALE(&step, &self->def->u.motion.jerk, seconds));
    ADD(&self->velocity, &self->velocity, SCALE(&step, &self->acceleration, seconds));
    ADD(&self->value, &self->value, SCALE(&step, &self->velocity, seconds));
}
