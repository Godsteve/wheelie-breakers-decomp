/* lib/libs/revoex_mp_mp_thread__801F41EC.c: MP_CheckKeepAlive. Belongs to lib/libs/revoex_mp_mp_thread.c, kept apart because its declarations differ from its neighbours'. */
/* 801F41EC size 0x160 likely: thread entry / control, call structure */
#include "wb/libs.h"

#pragma use_lmw_stmw off
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;
/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)


s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);
u32 OSGetTick(void);
u32 MP_GetConnectedBitmap(void);
s32 MP_DisconnectMemberA(u32 aid);
s32 fn_801F37A8(u32 aid);
s32 MP_IsMemberTimedOut(u32 aid, u32 tick);

/* children that were silent for the life time are told to leave; those already leaving get twice the time */
void MP_CheckKeepAlive(void) {
    u32 oldTick;
    u32 lifeTime = WORK->config.lifeTime;
    u32 tick;
    u32 connected;
    u32 timedOut;
    u32 lost;
    s32 enabled;
    u32 i;

    if (lifeTime == 0) {
        return;
    }
    oldTick = OSGetTick() - OSMillisecondsToTicks(lifeTime * 2);
    tick = OSGetTick() - OSMillisecondsToTicks(lifeTime);
    timedOut = 0;
    lost = 0;
    enabled = OSDisableInterrupts();
    connected = MP_GetConnectedBitmap();
    for (i = 1; i < MP_MAX_NODES; i++) {
        if ((connected & (1 << i)) && MP_IsMemberTimedOut(i, tick)) {
            if (WORK->disconnectReason[i] == 0) {
                timedOut |= 1 << i;
            } else if (MP_IsMemberTimedOut(i, oldTick)) {
                lost |= 1 << i;
            }
        }
    }
    OSRestoreInterrupts(enabled);
    for (i = 1; i < MP_MAX_NODES; i++) {
        if (timedOut & (1 << i)) {
            MP_DisconnectMemberA(i);
        } else if (lost & (1 << i)) {
            fn_801F37A8(i);
        }
    }
}
