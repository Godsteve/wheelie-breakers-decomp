#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

static inline MPWork *GetWork(void) { return *(MPWork **)&MP_Work; }
#define WORK GetWork()

OSTime OSGetTime(void);
void OSSleepTicks(OSTime ticks);
void *memset(void *dst, s32 value, u32 size);
void DCInvalidateRange(void *address, u32 size);
void WPADSetDisableChannel(s32 channel);
s32 WD_SetConfig(const WDConfig *config, u64 flags);
s32 WD_SetLinkState(s32 state);
s32 WD_GetLinkState(void);
s32 MP_UpdateBeacon(void);

static inline s32 SetDriverConfig(void) {
    WDConfig *config = &WORK->driverConfig;
    s32 result;

    memset(config, 0, sizeof(*config));
    config->mode = 4;
    config->beaconPeriod = WORK->config.beaconPeriod;
    config->maxNodes = WORK->config.maxNodes;
    config->unk0B2 = 0;
    config->unk138 = 0;
    config->unk0B1 = 0;
    config->channel = WORK->config.channel;
    result = WD_SetConfig(config, 0x3007F00000000ULL);
    if (result < 0) {
        return result;
    }
    return MP_RESULT_OK;
}

static inline void DisableChannel(void) {
    u8 *setting = (u8 *)0x800031A0;

    DCInvalidateRange(setting, 0x20);
    if (setting[2] != 0) {
        WPADSetDisableChannel(setting[2]);
    }
}

/* Starts the wireless play as the parent, the console that others join: checks the channel, sends the settings
 * and the beacon to the driver and waits until the radio is on. Returns MP_RESULT_OK or an error. */
s32 StartParent(void) {
    s32 result;
    OSTime limit;

    /* no channel is allowed, or not the one that was asked for (0 = any) */
    if (WORK->channelBitmap == 0 || (WORK->config.channel != 0 && !(WORK->channelBitmap & (1 << WORK->config.channel)))) {
        return -0xEE;
    }
    result = SetDriverConfig();
    if (result < 0) {
        return result;
    }
    result = MP_UpdateBeacon();
    if (result < 0) {
        return result;
    }
    /* radio on */
    result = WD_SetLinkState(1);
    if (result < 0) {
        return result;
    }
    /* wait up to 30 seconds, looking every 10 milliseconds */
    limit = OSGetTime() + (OSTime)OSMillisecondsToTicks(30000);
    while (WD_GetLinkState() == 0) {
        OSSleepTicks(OSMillisecondsToTicks((OSTime)10));
        if (OSGetTime() > limit) {
            return -0xEB;
        }
    }
    /* keep the Wii Remotes away from the channel in use, which stands in low memory at 0x800031A2 */
    DisableChannel();
    return MP_RESULT_OK;
}
