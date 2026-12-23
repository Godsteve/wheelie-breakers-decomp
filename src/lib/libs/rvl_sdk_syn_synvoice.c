/* lib/libs/rvl_sdk_syn_synvoice.c  0x801E2768-0x801E2774. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __HBMSYNSetVoiceToRelease(void *arg0);

/* 801E2768 size 0xC likely: state 3 */
void __HBMSYNSetVoiceToRelease(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x30) = 3;
}
