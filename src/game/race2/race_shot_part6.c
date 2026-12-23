/* game/race2/race_shot_part6.c  0x8009CF54-0x8009D160. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"


/* 8009CF54 size 0x20C proven: no callers; fills turn-rate tables 802A6958/802A6970 with degree to radian math */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* turn in radians for one step, from the speed in degrees per second and the frames left out between two steps */
static inline f32 TurnRate(f32 degrees, s32 skipFrames) {
    s32 skip = skipFrames;
    f32 step = degrees * (1.0f + skip) / 60.0f;
    return step * 3.1415927f / 180.0f;
}
extern "C" {
extern f32 sShotCourseTurnRate[6];
extern f32 sShotTargetTurnRate[6];

/* Static constructor of the file: turn rates for the homing levels 0 to 5. */
void __sinit_shot_cpp(void) {
    sShotCourseTurnRate[0] = 0.0f;
    sShotCourseTurnRate[1] = TurnRate(54.0f, 3);
    sShotCourseTurnRate[2] = TurnRate(85.5f, 2);
    sShotCourseTurnRate[3] = TurnRate(117.0f, 2);
    sShotCourseTurnRate[4] = TurnRate(148.5f, 1);
    sShotCourseTurnRate[5] = TurnRate(180.0f, 1);
    sShotTargetTurnRate[0] = 0.0f;
    sShotTargetTurnRate[1] = TurnRate(24.0f, 3);
    sShotTargetTurnRate[2] = TurnRate(48.0f, 3);
    sShotTargetTurnRate[3] = TurnRate(72.0f, 2);
    sShotTargetTurnRate[4] = TurnRate(96.0f, 2);
    sShotTargetTurnRate[5] = TurnRate(120.0f, 1);
}
}
#pragma cplusplus reset
#pragma pop
