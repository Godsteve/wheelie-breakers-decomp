#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

#define WORK (*(MPWork **)&MP_Work)

void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

#define SWAP16(v) ((((v) >> 8) & 0x00FF) | (((v) << 8) & 0xFF00))
#define SWAP32(v) \
    ((((v) >> 24) & 0x000000FF) | (((v) >> 8) & 0x0000FF00) | (((v) << 8) & 0x00FF0000) | (((v) << 24) & 0xFF000000))

/* the numbers in the beacon are little-endian */
void MPiMakeGameInfo(MPGameInfo *gameInfo) {
    u32 tgid;
    u32 length;
    u32 attribute;

    length = WORK->config.userGameInfoLength;
    tgid = WORK->config.tgid;
    if (length > sizeof(gameInfo->userGameInfo)) {
        length = sizeof(gameInfo->userGameInfo);
    }
    attribute = 0;
    if (WORK->config.entryFlag) {
        attribute |= 1;
    }
    if (WORK->config.multiBootFlag) {
        attribute |= 2;
    }
    memset(gameInfo, 0, sizeof(*gameInfo));
    gameInfo->magic = 0x100;
    gameInfo->version = 1;
    gameInfo->platform = 8;
    gameInfo->ggid = SWAP32(WORK->config.ggid);
    gameInfo->tgid = SWAP16(tgid);
    gameInfo->userGameInfoLength = length;
    memcpy(gameInfo->userGameInfo, WORK->config.userGameInfo, length);
    gameInfo->attribute = attribute;
    gameInfo->parentMaxSize = SWAP16(WORK->config.parentMaxSize);
    gameInfo->childMaxSize = SWAP16(WORK->config.childMaxSize);
}
