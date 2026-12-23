typedef struct NANDFileInfo NANDFileInfo;
typedef struct NANDCommandBlock NANDCommandBlock;
typedef void (*NANDCallback)(s32 result, NANDCommandBlock *block);

s32 nandSafeCloseAsync(NANDFileInfo *info, NANDCallback callback, NANDCommandBlock *block, s32 simple);

/* the last argument 1 means a file opened with NANDSimpleSafeOpenAsync, so the real name is probably NANDSimpleSafeCloseAsync */
s32 NANDSafeCloseAsync(NANDFileInfo *info, NANDCallback callback, NANDCommandBlock *block) {
    return nandSafeCloseAsync(info, callback, block, 1);
}
