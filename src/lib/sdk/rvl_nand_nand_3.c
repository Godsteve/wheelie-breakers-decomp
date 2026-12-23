/* lib/sdk/rvl_nand_nand_3.c  0x8016C160-0x8016C1C4. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 NANDGetStatus(s32 arg0, s32 arg1);
s32 nandConvertErrorCode();
M2C_UNK nandGetStatus(s32, s32, M2C_UNK, M2C_UNK, M2C_UNK);
s32 nandIsInitialized();

/* 8016C160 size 0x64 proven: nandGetStatus(.., 0, 0) */
s32 NANDGetStatus(s32 arg0, s32 arg1) {
    if (nandIsInitialized() != 0) {
        nandGetStatus(arg0, arg1, 0, 0, 0);
        return nandConvertErrorCode();
    }
    return -0x80;
}
