/* lib/libs/rvl_sdk_kpad_kpad_2.c  0x801B6C28-0x801B6C60. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void KPADDisableDPD(s32 chan);
void KPADEnableDPD(s32 chan);
extern KPADInside inside_kpads[];

/* 801B6C28 size 0x1C none:  */
/* Turns the pointer (infrared camera) off for one controller. It only clears the dpdEnabled option at +0x520;
 * KPADiSamplingCallback then changes the camera mode at the next sample. chan is the controller number. */
void KPADDisableDPD(s32 chan) {
    inside_kpads[chan].flags51E[2] = 0;
}

/* 801B6C44 size 0x1C none:  */
/* Turns the pointer (infrared camera) on for one controller. It only sets the dpdEnabled option at +0x520;
 * KPADiSamplingCallback then changes the camera mode at the next sample. chan is the controller number. */
void KPADEnableDPD(s32 chan) {
    inside_kpads[chan].flags51E[2] = 1;
}
