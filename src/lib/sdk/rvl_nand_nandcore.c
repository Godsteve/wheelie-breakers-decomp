/* lib/sdk/rvl_nand_nandcore.c  0x8016DED0-0x8016DF14. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 8016DED0 size 0x44 proven: nandGetType sync public */
enum { NAND_RESULT_NOT_READY = -128, NAND_RESULT_FATAL_ERROR = -102 };

typedef struct NANDCommandBlock {
    /* 0x00 */ void *userData;
    /* 0x04 */ void (*callback)(s32 result, struct NANDCommandBlock *block);
    /* 0x08 */ u8 unk08[0xB0];
} NANDCommandBlock;
typedef void (*NANDCallback)(s32 result, NANDCommandBlock *block);

s32 nandIsInitialized(void);
s32 nandConvertErrorCode(s32 result);
extern s32 s_libState_803B26C8;   /* 2 = ready */

s32 nandGetType(const char *path, u8 *type, NANDCommandBlock *block, s32 async, s32 privileged);

/* Finds out whether path is a file or a folder of the console memory and stores the answer in *type. */
s32 NANDGetType(const char *path, u8 *type) {
    /* 2: the library is ready */
    if (s_libState_803B26C8 != 2) {
        return NAND_RESULT_NOT_READY;
    }
    return nandConvertErrorCode(nandGetType(path, type, NULL, 0, 0));
}
