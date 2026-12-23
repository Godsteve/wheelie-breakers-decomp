/* lib/libs/revoex_mp_mp_wd.c  0x801F2184-0x801F2494. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

u16 MP_UpdateVTSF();
s32 MPiChangeBeacon(s32 arg0);
s32 MPiChangeVTSF(void);
s32 WD_ChangeBeacon(u16, s32);
s32 WD_ChangeVTSF(u16);

/* 801F2184 size 0x34 likely: WD_MpSendFrame */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

s32 WD_MpSendFrame(const void *data, u32 size, const WDMpFrameParam *frameParam);

#define SWAP16(v) ((((v) >> 8) & 0x00FF) | (((v) << 8) & 0xFF00))

/* Sends a frame through the wireless driver. The first 2 bytes of data are the header and change their byte
 * order. Returns 0, or the error of the driver. */
s32 MPiSendFrame(void *data, u32 size, const WDMpFrameParam *frameParam) {
    s32 result;

    *(u16 *)data = SWAP16(*(u16 *)data);        /* the driver wants the header in little-endian order */
    result = WD_MpSendFrame(data, (u16)size, frameParam);
    return result < 0 ? result : 0;
}

/* 801F21B8 size 0x28 likely: WD_ReceiveFrame */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
s32 WD_ReceiveFrame(void* buffer, u16 size);

/* Asks the wireless driver for one received frame and returns its result.
 * Not finished: the original keeps a normal call and a comparison whose result is not used; here the compiler
 * makes a jump of it. */
s32 MPiReceiveFrame(void* buffer, u32 size) {
    s32 result = WD_ReceiveFrame(buffer, size);

    /* No effect; probably the rest of a check. */
    if (result == 0) {
        result = 0;
    }
    return result;
}
#endif

/* 801F21E0 size 0x40 likely: WD_ChangeBeacon */
s32 MPiChangeBeacon(s32 arg0) {
    s32 temp_r3;

    temp_r3 = WD_ChangeBeacon(MP_UpdateVTSF(), arg0);
    return temp_r3 & (temp_r3 >> 0x1F);
}

/* 801F2220 size 0x30 likely: WD_ChangeVTSF */
s32 MPiChangeVTSF(void) {
    s32 temp_r3;

    temp_r3 = WD_ChangeVTSF(MP_UpdateVTSF());
    return temp_r3 & (temp_r3 >> 0x1F);
}

/* 801F2250 size 0x38 likely: WD_DisAssoc */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

s32 WD_DisAssoc(MACAddress *macAddress);

/* Ends the connection to one DS. Translates the parameter error of the driver to the one of this library; other
 * results stay as they are. */
s32 MPiDisAssoc(MACAddress *macAddress) {
    s32 result = WD_DisAssoc(macAddress);

    return result == WD_RESULT_ILLEGAL_PARAMETER ? MP_RESULT_ILLEGAL_PARAMETER : result;
}

/* 801F2288 size 0x1C0 likely: WD_SetLinkState */
#pragma push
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
#pragma pop

/* 801F2448 size 0x4C guess: thin wrapper around a WD call */
#define WB_R4H_MP
#include "wb/lib_r4h.h"

extern MPWork *const MP_Work;

/* the pointer lies among the constants, but it is written at the start and at the end */
#define WORK (*(MPWork **)&MP_Work)
extern s32 MP_UsedFlag;
extern s32 MP_Error;

/* Opens or closes the game for new players. Only the setting changes; it is seen after the next beacon update.
 * Returns MP_RESULT_OK or an error. */
s32 MPSetEntryFlag(s32 open) {
    if (!MP_UsedFlag) {
        return MP_RESULT_NOT_INITIALIZED;
    }
    if (MP_Error) {
        return MP_RESULT_FATAL_ERROR;
    }
    WORK->config.entryFlag = open ? 1 : 0;
    return MP_RESULT_OK;
}
