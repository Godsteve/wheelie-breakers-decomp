/* lib/sdk/rvl_nand_nand_2.c  0x8016B90C-0x8016B9E4. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 8016B90C size 0xD8 likely: ISFS_DeleteAsync with path check */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

enum { NAND_RESULT_NOT_READY = -128, NAND_RESULT_FATAL_ERROR = -102 };

typedef struct NANDCommandBlock {
    /* 0x00 */ void *userData;
    /* 0x04 */ void (*callback)(s32 result, struct NANDCommandBlock *block);
    /* 0x08 */ u8 unk08[0xB0];
} NANDCommandBlock;
typedef void (*NANDCallback)(s32 result, NANDCommandBlock *block);

s32 nandIsInitialized(void);
s32 nandConvertErrorCode(s32 result);
void nandGenerateAbsPath(char *absolutePath, const char *path);
s32 nandIsPrivatePath(const char *path);
void nandCallback(s32 result, void *block);
s32 ISFS_DeleteAsync(const char *path, void *callback, void *callbackArg);

static inline s32 DeleteAsync(const char *path, NANDCommandBlock *block) {
    char absolutePath[64] = "";

    nandGenerateAbsPath(absolutePath, path);
    if (nandIsPrivatePath(absolutePath)) {
        return NAND_RESULT_FATAL_ERROR;
    }
    return ISFS_DeleteAsync(absolutePath, nandCallback, block);
}

/* Starts deleting a file in the console memory. callback is called at the end; the return value only tells
 * whether the start was good. */
s32 NANDDeleteAsync(const char *path, NANDCallback callback, NANDCommandBlock *block) {
    if (!nandIsInitialized()) {
        return NAND_RESULT_NOT_READY;
    }
    block->callback = callback;
    return nandConvertErrorCode(DeleteAsync(path, block));
}
#pragma pop
