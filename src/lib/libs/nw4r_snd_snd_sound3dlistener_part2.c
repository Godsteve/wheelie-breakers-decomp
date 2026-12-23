/* lib/libs/nw4r_snd_snd_sound3dlistener_part2.c  0x802067FC-0x80206814. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void nw4r_snd_Sound3DListener_SetInteriorSize(void *arg0, f32 farg0);
void nw4r_snd_Sound3DListener_SetMaxVolumeDistance(void *arg0, f32 farg0);
void nw4r_snd_Sound3DListener_SetUnitDistance(void *arg0, f32 farg0);

/* 802067FC size 0x8 likely: writes +0x48 */
void nw4r_snd_Sound3DListener_SetInteriorSize(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x48) = farg0;
}

/* 80206804 size 0x8 likely: writes +0x4C */
void nw4r_snd_Sound3DListener_SetMaxVolumeDistance(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x4C) = farg0;
}

/* 8020680C size 0x8 likely: writes +0x50 */
void nw4r_snd_Sound3DListener_SetUnitDistance(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x50) = farg0;
}
