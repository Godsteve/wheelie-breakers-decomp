/* lib/libs/revoex_wd_wd_2.c  0x801F0B10-0x801F0BAC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void WD_GetLinkState(void);
s32 WD_SetLinkState(s32 arg0);
void *WDi_GetWork();
s32 WDi_Ioctlv(M2C_UNK, M2C_UNK, M2C_UNK, void *);
void *iosAllocAligned(s32, M2C_UNK, M2C_UNK);
M2C_UNK iosFree(s32, void *);

/* 801F0B10 size 0x88 likely: ioctlv 0x1002 */
s32 WD_SetLinkState(s32 arg0) {
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = iosAllocAligned(M2C_FIELD(WDi_GetWork(), s32 *, 8), 0xC, 0x20);
    M2C_FIELD(temp_r3, s32 *, 0) = (s32) (temp_r3 + 8);
    M2C_FIELD(temp_r3, s32 *, 8) = arg0;
    M2C_FIELD(temp_r3, s32 *, 4) = 4;
    temp_r31 = WDi_Ioctlv(0x1002, 1, 0, temp_r3);
    iosFree(M2C_FIELD(WDi_GetWork(), s32 *, 8), temp_r3);
    return temp_r31;
}

/* 801F0B98 size 0x14 likely: ioctl 0x1003 */
#define WDi_Ioctlv ((M2C_UNK (*)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK))WDi_Ioctlv)
void WD_GetLinkState(void) {
    WDi_Ioctlv(0x1003, 0, 0, 0);
}
#undef WDi_Ioctlv
