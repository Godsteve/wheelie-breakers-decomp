/* lib/libs/revoex_mp_mp_member__801F31D0.c: MP_InitMembers. Belongs to lib/libs/revoex_mp_mp_member.c, kept apart because its declarations differ from its neighbours'. */
/* 801F31D0 size 0x108 likely: member table handling, call structure */
#include "wb/libs.h"

#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);

/* Clears the list of connected consoles: addresses, disconnect reasons, link levels and last receive times.
 * Only the parent mode is supported; there the own console takes place 0. */
s32 MP_InitMembers(void) {
    s32 enabled;
    MACAddress *macAddress;

    /* one bit per connected console */
    WORK->connectedBitmap = 0;
    memset(WORK->memberAddress, 0, sizeof(WORK->memberAddress));
    memset(WORK->disconnectReason, 0, sizeof(WORK->disconnectReason));
    memset(WORK->linkLevels, 0, sizeof(WORK->linkLevels));
    memset(WORK->linkLevelIndex, 0, sizeof(WORK->linkLevelIndex));
    memset(WORK->lastTick, 0, sizeof(WORK->lastTick));
    switch (WORK->config.mode) {
    /* the parent is always number 0 and stores its own address there */
    case MP_MODE_PARENT:
        enabled = OSDisableInterrupts();
        WORK->aid = 0;
        macAddress = WORK->memberAddress;
        memcpy(macAddress, &WORK->macAddress, sizeof(MACAddress));
        WORK->disconnectReason[0] = 0;
        OSRestoreInterrupts(enabled);
        break;
    /* any other mode is not supported */
    default:
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    return MP_RESULT_OK;
}
