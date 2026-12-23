/* lib/libs/rvl_sdk_syn_syn.c  0x801E1644-0x801E1650. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void HBMSYNSetMasterVolume(void *arg0, s32 arg1);

/* 801E1644 size 0xC likely: position in the library object order, behaviour and call structure */
void HBMSYNSetMasterVolume(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x68) = (s32) (arg1 << 0x10);
}
