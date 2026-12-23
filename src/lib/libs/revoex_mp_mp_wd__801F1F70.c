/* lib/libs/revoex_mp_mp_wd__801F1F70.c: MPiCleanupWD. Belongs to lib/libs/revoex_mp_mp_wd.c, kept apart because its declarations differ from its neighbours'. */
/* 801F1F70 size 0x214 likely: thin wrapper around a WD call */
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

extern const MACAddress MPi_nullAddress;

OSTime OSGetTime(void);
void OSSleepTicks(OSTime ticks);
void *memset(void *dst, s32 value, u32 size);
s32 WD_Cleanup(void);
s32 WD_SetConfig(const WDConfig *config, u64 flags);
s32 WD_SetLinkState(s32 state);
s32 WD_GetLinkState(void);
s32 MPDisconnectAll(void);
s32 MPSetEntryFlag(s32 open);
s32 MPiIsEqualMacAddress(const MACAddress *a, const MACAddress *b);
s32 MP_UpdateBeacon(void);

static inline s32 SetDriverConfig(void) {
    WDConfig *settings = &WORK->driverConfig;
    s32 result;

    memset(settings, 0, sizeof(*settings));
    settings->mode = 4;
    settings->beaconPeriod = WORK->config.beaconPeriod;
    settings->maxNodes = WORK->config.maxNodes;
    settings->unk0B2 = 0;
    settings->unk138 = 0;
    settings->unk0B1 = 0;
    settings->channel = WORK->config.channel;
    result = WD_SetConfig(settings, 0x3007F00000000ULL);
    if (result < 0) {
        return result;
    }
    return MP_RESULT_OK;
}

static inline s32 CountMembers(void) {
    MPWork *work = WORK;
    u32 own = work->aid;
    u32 i;
    s32 count = 0;

    for (i = 0; i < MP_MAX_NODES; i++) {
        if (i != own && !MPiIsEqualMacAddress(&work->memberAddress[i], &MPi_nullAddress)) {
            count++;
        }
    }
    return count;
}

static inline s32 StopLink(void) {
    OSTime limit;
    s32 result;

    if (WD_GetLinkState() == 1) {
        result = WD_SetLinkState(0);
        if (result < 0) {
            return result;
        }
        limit = OSGetTime() + OSMillisecondsToTicks(30000);
        while (WD_GetLinkState() == 1) {
            OSSleepTicks(OSMillisecondsToTicks((OSTime)10));
            if (OSGetTime() > limit) {
                return MP_RESULT_TIMEOUT;
            }
        }
    }
    return MP_RESULT_OK;
}

/* Shuts the wireless driver down in good order: no new DS may join, all connected ones are disconnected, and
 * there is time for them to notice it. Then the driver is closed. */
void MPiCleanupWD(void) {
    if (WORK != (void *)0) {
        /* no more places, also shown in the beacon */
        WORK->config.maxNodes = 0;
        SetDriverConfig();
        if (MPSetEntryFlag(0) == MP_RESULT_OK) {
            MP_UpdateBeacon();
        }
        {
            /* one beacon time for each member, but 600 to 4000 milliseconds */
            s32 wait = WORK->config.beaconPeriod * CountMembers();

            if (wait < 600) {
                wait = 600;
            }
            if (wait > 4000) {
                wait = 4000;
            }
            MPDisconnectAll();
            OSSleepTicks(OSMillisecondsToTicks((OSTime)(u32)wait));
        }
    }
    StopLink();
    WD_Cleanup();
}
