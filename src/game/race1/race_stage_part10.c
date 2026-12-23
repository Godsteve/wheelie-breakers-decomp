/* game/race1/race_stage_part10.c  0x80052C70-0x80052CEC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 Stage_GetAreaVisibleList(s32 arg0, s32 arg1, s32 arg2);
s32 Stage_GetBikeColor(Stage *self, s32 arg1);
RaceVec3 Stage_GetGoalPost(Stage *self, s32 left);

/* 80052C70 size 0x28 tested: returns row of +0x10EC or +0x17F4 | live: with debug byte +0x115 the screen prints Area:2[ 3 4 15 1] */
s32 Stage_GetAreaVisibleList(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return arg0 + (arg1 * 0x3C) + 0x10EC;
    }
    return arg0 + (arg1 * 0x3C) + 0x17F4;
}

/* 80052C98 size 0x14 proven: returns +0x290C + i*3, filled by the BikeColor parser */
s32 Stage_GetBikeColor(Stage *self, s32 arg1) {
    return (s32) &self->bikeColor[0][(arg1 * 4) - arg1];
}

/* 80052CAC size 0x40 likely: returns +0x444 or +0x450 | live: ran only where expected */
/* Returns one end of the goal line: the left one when left is set, otherwise the right one. */
RaceVec3 Stage_GetGoalPost(Stage *self, s32 left) {
    if (left) {
        return self->goalPostLeft;
    }
    return self->goalPostRight;
}
