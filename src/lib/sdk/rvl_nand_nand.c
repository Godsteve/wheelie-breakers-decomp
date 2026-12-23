/* lib/sdk/rvl_nand_nand.c  0x8016B660-0x8016B6D4. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 NANDPrivateCreate(s32 arg0, s32 arg1, s32 arg2);
s32 nandConvertErrorCode();
M2C_UNK nandCreate(s32, s32, s32, M2C_UNK, M2C_UNK, M2C_UNK);
s32 nandIsInitialized();

/* 8016B660 size 0x74 proven: nandCreate with the private flag */
s32 NANDPrivateCreate(s32 arg0, s32 arg1, s32 arg2) {
    if (nandIsInitialized() != 0) {
        nandCreate(arg0, arg1, arg2, 0, 0, 1);
        return nandConvertErrorCode();
    }
    return -0x80;
}
