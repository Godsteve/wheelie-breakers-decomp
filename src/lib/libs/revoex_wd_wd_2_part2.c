/* lib/libs/revoex_wd_wd_2_part2.c  0x801F0D24-0x801F0E40. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 WD_ChangeVTSF(s16 arg0);
s32 WD_DisAssoc(s32 arg0);
void *WDi_GetWork();
s32 WDi_Ioctlv(M2C_UNK, M2C_UNK, M2C_UNK, void *);
void *iosAllocAligned(s32, M2C_UNK, M2C_UNK);
M2C_UNK iosFree(s32, void *);
M2C_UNK memcpy(s32, s32, M2C_UNK);

/* 801F0D24 size 0x88 likely: ioctlv 0x1010 */
s32 WD_ChangeVTSF(s16 arg0) {
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = iosAllocAligned(M2C_FIELD(WDi_GetWork(), s32 *, 8), 0xC, 0x20);
    M2C_FIELD(temp_r3, s16 *, 8) = arg0;
    M2C_FIELD(temp_r3, void **, 0) = (void *) (temp_r3 + 8);
    M2C_FIELD(temp_r3, s32 *, 4) = 2;
    temp_r31 = WDi_Ioctlv(0x1010, 1, 0, temp_r3);
    iosFree(M2C_FIELD(WDi_GetWork(), s32 *, 8), temp_r3);
    return temp_r31;
}

/* 801F0DAC size 0x94 likely: ioctlv 0x1007 */
s32 WD_DisAssoc(s32 arg0) {
    s32 temp_r0;
    s32 temp_r31;
    void *temp_r3;

    temp_r3 = iosAllocAligned(M2C_FIELD(WDi_GetWork(), s32 *, 8), 0x10, 0x20);
    temp_r0 = temp_r3 + 8;
    M2C_FIELD(temp_r3, s32 *, 0) = temp_r0;
    memcpy(temp_r0, arg0, 6);
    M2C_FIELD(temp_r3, s32 *, 4) = 6;
    temp_r31 = WDi_Ioctlv(0x1007, 1, 0, temp_r3);
    iosFree(M2C_FIELD(WDi_GetWork(), s32 *, 8), temp_r3);
    return temp_r31;
}
