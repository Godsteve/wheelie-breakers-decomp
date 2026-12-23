/* game/engine/system_pad__8001BAD0.c: Pad_WriteGameData. Belongs to game/engine/system_pad.c, kept apart because its declarations differ from its neighbours'. */
/* 8001BAD0 size 0xFC proven: WPADSetGameTitle then WPADWriteGameData or a check read first */
#include "wb/engine.h"

typedef struct PadState {
    /* 0x00 */ s32 probeResult;
    /* 0x04 */ s32 deviceState;
    /* 0x08 */ s32 connectTimer;
    /* 0x0C */ u32 hold;
    /* 0x10 */ u32 trig;
    /* 0x14 */ u32 release;
    /* 0x18 */ u8 unk18[0x54];
    /* 0x6C */ u32 classicHold;
    /* 0x70 */ u32 classicTrig;
    /* 0x74 */ u32 classicRelease;
    /* 0x78 */ u8 unk78[0x18];
} PadState;
typedef struct Pads {
    /* 0x000 */ PadState pads[4];
    /* 0x240 */ u8 ready;
    /* 0x244 */ f32 repeatDelay;
    /* 0x248 */ s32 repeatWait[4];
    /* 0x258 */ u32 repeatButtons[4];
    /* 0x268 */ f32 repeatPulse;
    /* 0x26C */ u32 motionMode; /* WPAD data format without extension */
    /* 0x270 */ u8 enabled[4];
    /* 0x274 */ void *unk274; /* 0x40 bytes */
    /* 0x278 */ s32 gameDataResult[4];
    /* 0x288 */ s32 gameDataError[4];
    /* 0x298 */ s32 gameDataState[4]; /* 1 check read, 2 read, 3 write, 4 verify read, 5 done */
    /* 0x2A8 */ s32 gameDataRetry[4];
    /* 0x2B8 */ u8 gameDataCheck[4][0xF30];
    /* 0x3F78 */ void *gameDataBuffer[4];
    /* 0x3F88 */ u16 gameDataSize[4];
} Pads;
/* low half of a button mask: Wii Remote, high half: Classic Controller */
#define PAD_CORE 0x101
#define PAD_CLASSIC 0x104
s32 Pad_HasFeature(Pads *self, s32 pad, s32 feature);
#define PAD_REPEAT 0x80000000 /* set by KPAD when a held button repeats */
void WPADSetGameTitleUtf16(const u16 *title);
s32 WPADWriteGameData(s32 channel, void *buffer, u16 size, u32 offset, void (*callback)(s32, s32));
s32 WPADReadGameData(s32 channel, void *buffer, u16 size, u32 offset, void (*callback)(s32, s32));
void Pad_GameDataCallback(s32 channel, s32 result);

/* skipCheck: write at once instead of reading the old data first */
s32 Pad_WriteGameData(Pads *self, s32 pad, void *buffer, u16 size, const u16 *title, s32 skipCheck) {
    s32 result;

    WPADSetGameTitleUtf16(title);
    if (skipCheck) {
        self->gameDataState[pad] = 3;
        self->gameDataResult[pad] = 1;
        result = WPADWriteGameData(pad, buffer, size, 0, Pad_GameDataCallback);
        self->gameDataResult[pad] = 1;
        self->gameDataError[pad] = 1;
        self->gameDataRetry[pad] = 0;
    } else {
        self->gameDataError[pad] = 1;
        self->gameDataState[pad] = 1;
        self->gameDataRetry[pad] = 0;
        self->gameDataResult[pad] = 1;
        result = WPADReadGameData(pad, self->gameDataCheck[pad], size, 0, Pad_GameDataCallback);
        if (result == -5) {
            self->gameDataError[pad] = result;
            self->gameDataState[pad] = 5;
        }
    }
    self->gameDataBuffer[pad] = buffer;
    self->gameDataSize[pad] = size;
    return result;
}
