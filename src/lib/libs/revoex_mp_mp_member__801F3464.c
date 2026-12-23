/* lib/libs/revoex_mp_mp_member__801F3464.c: MP_AddMember. Belongs to lib/libs/revoex_mp_mp_member.c, kept apart because its declarations differ from its neighbours'. */
/* 801F3464 size 0x15C likely: member table handling, call structure */
#include "wb/libs.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
u32 OSGetTick(void);
void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
s32 MPiDisAssoc(MACAddress *macAddress);
void MP_PostConnectCallback(u32 aid, const MACAddress *macAddress, const u8 *userData, u32 length);
void MPiResetPortByAid(u32 aid);

static inline s32 AddMember(u32 aid, const MACAddress *macAddress, const u8 *userData, u32 length) {
    s32 enabled;
    s32 accepted = 0;

    if (aid >= MP_MAX_NODES) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    if (length > 0x20) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    if (WORK->config.entryFlag) {
        accepted = 1;
    }
    enabled = OSDisableInterrupts();
    memcpy(&WORK->memberAddress[aid], macAddress, sizeof(MACAddress));
    WORK->disconnectReason[aid] = 0;
    memset(WORK->linkLevels[aid], 0, sizeof(WORK->linkLevels[aid]));
    WORK->linkLevelIndex[aid] = 0;
    WORK->lastTick[aid] = OSGetTick();
    if (accepted) {
        WORK->connectedBitmap |= 1 << aid;
    } else {
        WORK->connectedBitmap &= ~(1 << aid);
    }
    MPiResetPortByAid(aid);
    OSRestoreInterrupts(enabled);
    if (!accepted) {
        MPiDisAssoc((MACAddress *)macAddress);
    } else {
        MP_PostConnectCallback(aid, macAddress, userData, length);
    }
    return MP_RESULT_OK;
}

/* Adds a newly connected console: stores its address, resets its counters and reports the connection. When the
 * settings allow no new members, the console is disconnected again. userData may have at most 0x20 bytes. */
void MP_AddMember(u32 aid, const MACAddress *macAddress, const u8 *userData, u32 length) {
    AddMember(aid, macAddress, userData, length);
}
