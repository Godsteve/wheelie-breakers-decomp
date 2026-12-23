/* lib/sdk/rvl_nand_nandopenclose_3.c  0x8016D0D0-0x8016D27C. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 ISFS_Close(s32);
s32 ISFS_Delete(void *);
s32 NANDSimpleSafeCancel(void *arg0);
s32 nandConvertErrorCode();
s32 nandIsInitialized();

/* 8016D0D0 size 0x1AC guess: cancels a simple safe open */
s32 NANDSimpleSafeCancel(void *arg0) {
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3;

    if (nandIsInitialized() == 0) {
        return -0x80;
    }
    temp_r3 = M2C_FIELD(arg0, u8 *, 0x88);
    if (temp_r3 == 1) {
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x89);
        if ((s32) temp_r0 == 0) {
            return 0;
        }
        if (temp_r0 == 2) {
            ISFS_Close(M2C_FIELD(arg0, s32 *, 0));
            return nandConvertErrorCode();
        }
        return -8;
    }
    if ((u8) (temp_r3 + 0xFE) <= 1U) {
        temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x89);
        if (temp_r0_2 == 8) {
            return -8;
        }
        if (temp_r0_2 == 7) {
            if (ISFS_Delete(arg0 + 0x48) == 0) {
                M2C_FIELD(arg0, u8 *, 0x89) = 0U;
                goto block_15;
            }
            return nandConvertErrorCode();
        }
block_15:
        if ((u8) M2C_FIELD(arg0, u8 *, 0x89) == 6) {
            if (ISFS_Delete(arg0 + 0x48) == 0) {
                M2C_FIELD(arg0, u8 *, 0x89) = 2U;
                goto block_19;
            }
            return nandConvertErrorCode();
        }
block_19:
        if ((u8) M2C_FIELD(arg0, u8 *, 0x89) == 5) {
            if (ISFS_Close(M2C_FIELD(arg0, s32 *, 0)) == 0) {
                M2C_FIELD(arg0, u8 *, 0x89) = 4U;
                goto block_23;
            }
            return nandConvertErrorCode();
        }
block_23:
        if ((u8) M2C_FIELD(arg0, u8 *, 0x89) == 4) {
            if (ISFS_Delete(arg0 + 0x48) == 0) {
                M2C_FIELD(arg0, u8 *, 0x89) = 2U;
                goto block_27;
            }
            return nandConvertErrorCode();
        }
block_27:
        if ((u8) M2C_FIELD(arg0, u8 *, 0x89) == 2) {
            if (ISFS_Close(M2C_FIELD(arg0, s32 *, 4)) == 0) {
                M2C_FIELD(arg0, u8 *, 0x89) = 0U;
                goto block_31;
            }
            return nandConvertErrorCode();
        }
block_31:
        if ((u8) M2C_FIELD(arg0, u8 *, 0x89) <= 1U) {
            return 0;
        }
        return -0x40;
    }
    return -8;
}
