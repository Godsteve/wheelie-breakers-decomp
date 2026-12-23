/* game/race1/race_stage__8005210C.c: Stage_GetDrawPointPosition. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 8005210C size 0x4C likely: copies +0x468[i] | live: ran only where expected */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
/* Returns the position of a draw point, or 0, 0, 0 when the number is wrong. A number equal to the count is let
 * through too, which looks like a small mistake. */
VEC3 Stage_GetDrawPointPosition(Stage *self, s32 pointNo) {
    if (pointNo < 0 || pointNo > self->drawPointCount) {
        return VEC3(0.0f, 0.0f, 0.0f);
    }
    return *(VEC3 *)&self->drawPointPos[pointNo];
}
}
#pragma cplusplus reset
