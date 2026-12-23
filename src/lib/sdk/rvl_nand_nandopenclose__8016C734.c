/* lib/sdk/rvl_nand_nandopenclose__8016C734.c: NANDSimpleSafeOpenAsync. Belongs to lib/sdk/rvl_nand_nandopenclose.c, kept apart because its declarations differ from its neighbours'. */
/* 8016C734 size 0x2C likely: wrapper of the safe open core */
#include "wb/sdk.h"

enum { NAND_RESULT_NOT_READY = -128, NAND_RESULT_FATAL_ERROR = -102 };

typedef struct NANDCommandBlock {
    /* 0x00 */ void *userData;
    /* 0x04 */ void (*callback)(s32 result, struct NANDCommandBlock *block);
    /* 0x08 */ u8 unk08[0xB0];
} NANDCommandBlock;
typedef void (*NANDCallback)(s32 result, NANDCommandBlock *block);

s32 nandIsInitialized(void);
s32 nandConvertErrorCode(s32 result);
struct NANDFileInfo;

s32 nandSafeOpenAsync(const char *path, struct NANDFileInfo *info, u8 access, void *buffer, u32 bufferSize, NANDCallback callback,
                      NANDCommandBlock *block, s32 privileged, s32 simple);

/* Starts opening a file in the console memory in the safe way, where changes are made to a copy. buffer is used
 * for making the copy. callback is called at the end. */
s32 NANDSimpleSafeOpenAsync(const char *path, struct NANDFileInfo *info, u8 access, void *buffer, u32 bufferSize, NANDCallback callback,
                            NANDCommandBlock *block) {
    return nandSafeOpenAsync(path, info, access, buffer, bufferSize, callback, block, 0, 1);
}
