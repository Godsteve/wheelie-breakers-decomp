/* game/race1/race_bike_wheel_part3.c  0x8006549C-0x800654AC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void BikeWheel_GetWorldPos(s32 arg0, s32 arg1, s32 arg2);
f32 Mtx34_MultVec(s32 arg0, s32 arg1, s32 arg2);

/* 8006549C size 0x10 likely: copies the wheel position | live: ran only where expected */
void BikeWheel_GetWorldPos(s32 arg0, s32 arg1, s32 arg2) {
    Mtx34_MultVec(arg0, arg2, arg1 + 0x48);
}
