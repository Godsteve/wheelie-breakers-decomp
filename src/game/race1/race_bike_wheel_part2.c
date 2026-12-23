/* game/race1/race_bike_wheel_part2.c  0x80064A2C-0x80064A38. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void BikeWheel_CalcTireForce(void *wheel, void *param, s32 upVec);
void BikeWheel_UpdateTire(s32 wheel, s32 param);

/* 80064A2C size 0xC tested: tail call to the tyre force | live: off: tyre force and wheel frozen */
/* Calculates the tyre force of the wheel with its own matrix at +0xD0. */
void BikeWheel_UpdateTire(s32 wheel, s32 param) {
    BikeWheel_CalcTireForce((void *) wheel, wheel + 0xD0, param);
}
