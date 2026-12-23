/* lib/libs/revoex_mp_mp_member__801F3378.c: MP_DisconnectMember. Belongs to lib/libs/revoex_mp_mp_member.c, kept apart because its declarations differ from its neighbours'. */
/* 801F3378 size 0xEC likely: member table handling, call structure */
#include "wb/libs.h"

#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)
extern const MACAddress MPi_nullAddress;

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
void *memcpy(void *dst, const void *src, u32 size);
s32 MPiIsEqualMacAddress(const MACAddress *a, const MACAddress *b);
s32 MPiDisAssoc(MACAddress *macAddress);
void MP_RemoveMember(u32 aid, u32 reason, const MACAddress *macAddress);

/* Disconnects the console with number aid. timedOut chooses the stored reason, force removes the console from
 * the list even if the wireless driver did not report a problem. Returns the result of the driver request. */
s32 MP_DisconnectMember(u32 aid, s32 timedOut, s32 force) {
    MACAddress macAddress;
    MACAddress *addresses;
    MPWork *work;
    s32 result;
    u16 reason;
    s32 enabled;

    if (aid >= MP_MAX_NODES) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    /* 0x8001: no answer in time, 0xF002: disconnected on request */
    reason = timedOut ? 0x8001 : 0xF002;
    /* copy the address first, because removing the member clears it */
    enabled = OSDisableInterrupts();
    work = WORK;
    addresses = work->memberAddress;
    memcpy(&macAddress, &addresses[aid], sizeof(macAddress));
    work->disconnectReason[aid] = reason;
    OSRestoreInterrupts(enabled);
    /* an all-zero address means that this place is empty */
    if (MPiIsEqualMacAddress(&addresses[aid], &MPi_nullAddress)) {
        return MP_RESULT_ILLEGAL_PARAMETER;
    }
    result = MPiDisAssoc(&macAddress);
    /* the driver does not know this console, so at least the own list must be cleaned */
    if (result == MP_RESULT_ILLEGAL_PARAMETER) {
        force = 1;
    }
    if (force) {
        MP_RemoveMember(aid, reason, &macAddress);
    }
    return result;
}
