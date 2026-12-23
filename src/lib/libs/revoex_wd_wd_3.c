/* lib/libs/revoex_wd_wd_3.c  0x801F1124-0x801F11A8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 WD_ReceiveFrame(s32 arg0, s32 arg1);
void *WDi_GetWork();
s32 WDi_Ioctlv(M2C_UNK, M2C_UNK, M2C_UNK, void *);
void *iosAllocAligned(s32, M2C_UNK, M2C_UNK);
M2C_UNK iosFree(s32, void *);

/* 801F1124 size 0x84 likely: ioctlv 0x8000 */
s32 WD_ReceiveFrame(s32 arg0, s32 arg1) {
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = iosAllocAligned(M2C_FIELD(WDi_GetWork(), s32 *, 8), 8, 0x20);
    M2C_FIELD(temp_r3, s32 *, 0) = arg0;
    M2C_FIELD(temp_r3, s32 *, 4) = arg1;
    temp_r31 = WDi_Ioctlv(0x8000, 0, 1, temp_r3);
    iosFree(M2C_FIELD(WDi_GetWork(), s32 *, 8), temp_r3);
    return temp_r31;
}
