/* game/race1/system_sound_manager_part4.c  0x8005BF2C-0x8005BF48. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void SoundVec3_Copy(RaceVec3 *dst, const RaceVec3 *src);

/* 8005BF2C size 0x1C likely: copies three floats | live: ran only where expected */
/* Copies a vector. */
void SoundVec3_Copy(RaceVec3 *dst, const RaceVec3 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}
