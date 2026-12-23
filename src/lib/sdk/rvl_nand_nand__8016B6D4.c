/* lib/sdk/rvl_nand_nand__8016B6D4.c: NANDCreateAsync. Belongs to lib/sdk/rvl_nand_nand.c, kept apart because its declarations differ from its neighbours'. */
/* 8016B6D4 size 0x78 proven: nandCreate async, callback in the command block */
#include "wb/sdk.h"

#pragma use_lmw_stmw off

enum { NAND_RESULT_NOT_READY = -128, NAND_RESULT_FATAL_ERROR = -102 };

typedef struct NANDCommandBlock {
    /* 0x00 */ void *userData;
    /* 0x04 */ void (*callback)(s32 result, struct NANDCommandBlock *block);
    /* 0x08 */ u8 unk08[0xB0];
} NANDCommandBlock;
typedef void (*NANDCallback)(s32 result, NANDCommandBlock *block);

s32 nandIsInitialized(void);
s32 nandConvertErrorCode(s32 result);
s32 nandCreate(const char *path, u8 permission, u8 attribute, NANDCommandBlock *block, s32 async, s32 privileged);

/* Starts creating a file in the console memory. callback is called at the end; the return value only tells
 * whether the start was good. */
s32 NANDCreateAsync(const char *path, u8 permission, u8 attribute, NANDCallback callback, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return NAND_RESULT_NOT_READY;
    }
    block->callback = callback;
    return nandConvertErrorCode(nandCreate(path, permission, attribute, block, 1, 0));
}
