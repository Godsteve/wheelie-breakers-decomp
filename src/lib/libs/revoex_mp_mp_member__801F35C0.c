/* lib/libs/revoex_mp_mp_member__801F35C0.c: MP_RemoveMember. Belongs to lib/libs/revoex_mp_mp_member.c, kept apart because its declarations differ from its neighbours'. */
/* 801F35C0 size 0x13C likely: member table handling, call structure */
#include "wb/libs.h"

#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void *memset(void *dst, s32 value, u32 size);
s32 MPiIsEqualMacAddress(const MACAddress *a, const MACAddress *b);
void MP_PostDisconnectCallback(u32 aid, u32 reason, const MACAddress *macAddress);
void MPiResetPortByAid(u32 aid);

/* forgets a child and tells the program about it */
void MP_RemoveMember(u32 aid, u32 reason, const MACAddress *macAddress) {
    s32 connected;
    s32 enabled;

    if (aid >= MP_MAX_NODES) {
        return;
    }
    enabled = OSDisableInterrupts();
    MPiResetPortByAid(aid);
    connected = ((1 << aid) & MP_Work->connectedBitmap) != 0;
    if (connected && MPiIsEqualMacAddress(&MP_Work->memberAddress[aid], macAddress) && MP_Work->disconnectReason[aid] != 0) {
        reason = MP_Work->disconnectReason[aid];
    }
    memset(&MP_Work->memberAddress[aid], 0, sizeof(MP_Work->memberAddress[aid]));
    MP_Work->disconnectReason[aid] = 0;
    MP_Work->connectedBitmap &= ~(1 << aid);
    memset(MP_Work->linkLevels[aid], 0, sizeof(MP_Work->linkLevels[aid]));
    MP_Work->linkLevelIndex[aid] = 0;
    MP_Work->lastTick[aid] = 0;
    OSRestoreInterrupts(enabled);
    if (connected) {
        MP_PostDisconnectCallback(aid, reason, macAddress);
    }
}
