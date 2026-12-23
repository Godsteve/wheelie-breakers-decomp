/* game/race1/race_stage_part9.c  0x80052158-0x80052190. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 Stage_IsDrawPointActive(Stage *self, s32 pointNo);

/* 80052158 size 0x38 tested: tests +0xB70[i] | live: forced 0: computer racers stop steering to draw points (22 to 0 percent) */
/* Returns 1 when a draw point can be taken, 0 when it is gone for now or the number is wrong. */
s32 Stage_IsDrawPointActive(Stage *self, s32 pointNo) {
    if (pointNo < 0 || pointNo > self->drawPointCount) {
        return 0;
    }
    return !(self->drawPointFlags[pointNo] & 1);
}
