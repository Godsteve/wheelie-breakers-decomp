/* game/engine/system_pad__8001A08C.c: Pad_Update. Belongs to game/engine/system_pad.c, kept apart because its declarations differ from its neighbours'. */
/* 8001A08C size 0x854 proven: KPADRead for four channels, game data state machine */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct Pads;
struct VEC2 { f32 x, y; };
struct KPADStatus {
    u32 hold; /* 0x00 */
    u32 trig; /* 0x04 */
    u32 release; /* 0x08 */
    VEC3 acc; /* 0x0C */
    f32 accValue; /* 0x18 */
    f32 accSpeed; /* 0x1C */
    VEC2 pos; /* 0x20 */
    VEC2 vec; /* 0x28 */
    f32 speed; /* 0x30 */
    VEC2 horizon; /* 0x34 */
    VEC2 horizonVec; /* 0x3C */
    f32 horizonSpeed; /* 0x44 */
    f32 dist; /* 0x48 */
    f32 distVec; /* 0x4C */
    f32 distSpeed; /* 0x50 */
    VEC2 accVertical; /* 0x54 */
    u8 devType; /* 0x5C */
    s8 remoteError; /* 0x5D */
    s8 posValid; /* 0x5E */
    u8 format; /* 0x5F */
    struct Classic {
        u32 hold; /* 0x60 */
        u32 trig; /* 0x64 */
        u32 release; /* 0x68 */
        f32 leftStickX, leftStickY; /* 0x6C */
        f32 rightStickX, rightStickY; /* 0x74 */
        f32 leftTrigger, rightTrigger; /* 0x7C */
    } classic;
};
struct PadState { /* size 0x90 */
    s32 probeResult; /* 0x00 */
    s32 deviceState; /* 0x04, 0 core, 1 nunchuk, 2 classic, 0xFD none */
    s32 connectTimer; /* 0x08 */
    KPADStatus status; /* 0x0C */
};
struct HBMController { /* size 0x10 */
    KPADStatus *kpad; /* 0x0 */
    f32 x, y; /* 0x4, pointer from -1 to 1 */
    s32 deviceType; /* 0xC */
};
struct HBMControllerData {
    HBMController wiiCon[4];
};
struct Pads {
    PadState pads[4]; /* 0x000 */
    u8 ready; /* 0x240 */
    f32 repeatDelay; /* 0x244 */
    s32 repeatWait[4]; /* 0x248 */
    u32 repeatButtons[4]; /* 0x258 */
    f32 repeatPulse; /* 0x268 */
    u32 motionMode; /* 0x26C */
    u8 enabled[4]; /* 0x270 */
    HBMControllerData *homeButton; /* 0x274 */
    s32 gameDataResult[4]; /* 0x278, 1 while a transfer runs */
    s32 gameDataError[4]; /* 0x288 */
    s32 gameDataState[4]; /* 0x298, 1 check read, 2 read, 3 write, 4 verify read, 5 done */
    s32 gameDataRetry[4]; /* 0x2A8 */
    u8 gameDataCheck[4][0xF30]; /* 0x2B8 */
    void *gameDataBuffer[4]; /* 0x3F78 */
    u16 gameDataSize[4]; /* 0x3F88 */
};
s32 WPADGetStatus(void);
void WPADSetConnectCallback(s32 channel, void (*callback)(s32, s32));
s32 WPADProbe(s32 channel, u32 *type);
s32 KPADiRead(s32 channel, KPADStatus *status, u32 count);
s32 WPADReadGameData(s32 channel, void *buffer, u16 size, u16 offset, void (*callback)(s32, s32));
s32 WPADWriteGameData(s32 channel, const void *buffer, u16 size, u16 offset, void (*callback)(s32, s32));
void Pad_ConnectCallback(s32 channel, s32 result);
void Pad_GameDataCallback(s32 channel, s32 result);
s32 memcmp(const void *a, const void *b, u32 size);

#define PAD_COUNT 4
/* buttons of the Classic Controller */
#define CLASSIC_UP 0x0001
#define CLASSIC_LEFT 0x0002
#define CLASSIC_DOWN 0x4000
#define CLASSIC_RIGHT 0x8000

static inline void Pad_StartRead(Pads *self, s32 index, void *buffer, u16 size) {
    self->gameDataResult[index] = 1;
    WPADReadGameData(index, buffer, size, 0, Pad_GameDataCallback);
}
static inline void Pad_StartWrite(Pads *self, s32 index, void *buffer, u16 size) {
    self->gameDataResult[index] = 1;
    WPADWriteGameData(index, buffer, size, 0, Pad_GameDataCallback);
}
static inline void ClampUnit(f32 *out, f32 value) {
    if (value > 1.0f) {
        *out = 1.0f;
    } else if (value < -1.0f) {
        *out = -1.0f;
    } else {
        *out = value;
    }
}

#define CLAMP_UNIT(x) ((x) > 1.0f ? 1.0f : (x) < -1.0f ? -1.0f : (x))
static inline s32 Pad_IsClassic(Pads *self, u32 index) {
    s32 result = 0;
    if ((s32)index >= 0 && (s32)index < PAD_COUNT && self->pads[index].deviceState == 2) {
        result = 1;
    }
    return result;
}
/* reads the four controllers, moves the pointers of the HOME menu and drives the transfers of the game data */
void Pad_Update(Pads *self) {
    s32 result;

    if (!self->ready) {
        if (WPADGetStatus() == 3) {
            for (s32 i = 0; i < PAD_COUNT; i++) {
                WPADSetConnectCallback(i, Pad_ConnectCallback);
            }
            self->ready = 1;
        }
        return;
    }
    for (s32 i = 0; i < PAD_COUNT; i++) {
        u32 type;
        self->pads[i].probeResult = WPADProbe(i, &type);
        if (self->pads[i].connectTimer > 0) {
            self->pads[i].connectTimer--;
        }
        if (self->pads[i].deviceState != 0xFD) {
            KPADStatus status;
            if (KPADiRead(i, &status, 1) != 0) {
                self->pads[i].status = status;
            } else {
                self->pads[i].status.hold &= 0x7FFFFFFF;
                self->pads[i].status.trig = 0;
                self->pads[i].status.release = 0;
            }
        }
    }
    for (s32 i = 0; i < PAD_COUNT; i++) {
        if (self->repeatWait[i] > 0) {
            self->repeatWait[i]--;
        }
    }
    for (s32 i = 0; i < PAD_COUNT; i++) {
        if (self->pads[i].probeResult == -1) {
            self->homeButton->wiiCon[i].kpad = NULL;
        } else {
            self->homeButton->wiiCon[i].kpad = &self->pads[i].status;
        }
        self->homeButton->wiiCon[i].deviceType = self->pads[i].deviceState;
        s32 usesClassic = 0;
        if (Pad_IsClassic(self, i)) {
            u32 hold = self->pads[i].status.classic.hold;
            f32 step = 0.03515625f;
            f32 diagonal = 0.03515625f * 0.7071f;
            s32 moved = 0;
            if (hold & CLASSIC_UP) {
                if (hold & CLASSIC_LEFT) {
                    self->homeButton->wiiCon[i].x -= diagonal;
                    self->homeButton->wiiCon[i].y -= diagonal;
                } else if (hold & CLASSIC_RIGHT) {
                    self->homeButton->wiiCon[i].x += diagonal;
                    self->homeButton->wiiCon[i].y -= diagonal;
                } else {
                    self->homeButton->wiiCon[i].y -= step;
                }
                moved = 1;
            } else if (hold & CLASSIC_DOWN) {
                if (hold & CLASSIC_LEFT) {
                    self->homeButton->wiiCon[i].x -= diagonal;
                    self->homeButton->wiiCon[i].y += diagonal;
                } else if (hold & CLASSIC_RIGHT) {
                    self->homeButton->wiiCon[i].x += diagonal;
                    self->homeButton->wiiCon[i].y += diagonal;
                } else {
                    self->homeButton->wiiCon[i].y += step;
                }
                moved = 1;
            } else if (hold & CLASSIC_LEFT) {
                self->homeButton->wiiCon[i].x -= step;
                moved = 1;
            } else if (hold & CLASSIC_RIGHT) {
                self->homeButton->wiiCon[i].x += step;
                moved = 1;
            }
            if (moved) {
                usesClassic = 1;
                ClampUnit(&self->homeButton->wiiCon[i].x, self->homeButton->wiiCon[i].x);
                ClampUnit(&self->homeButton->wiiCon[i].y, self->homeButton->wiiCon[i].y);
            } else {
                f32 stickX = self->pads[i].status.classic.leftStickX / 28.444445f;
                f32 stickY = self->pads[i].status.classic.leftStickY / 28.444445f;
                stickX = CLAMP_UNIT(stickX);
                stickY = CLAMP_UNIT(stickY);
                if (0.0f != stickX || 0.0f != stickY) {
                    usesClassic = 1;
                    self->homeButton->wiiCon[i].x += stickX;
                    self->homeButton->wiiCon[i].y -= stickY;
                    ClampUnit(&self->homeButton->wiiCon[i].x, self->homeButton->wiiCon[i].x);
                    ClampUnit(&self->homeButton->wiiCon[i].y, self->homeButton->wiiCon[i].y);
                }
            }
        }
        if (!usesClassic && self->pads[i].status.posValid > 0) {
            self->homeButton->wiiCon[i].x = self->pads[i].status.pos.x;
            self->homeButton->wiiCon[i].y = self->pads[i].status.pos.y;
        }
    }
    for (s32 i = 0; i < PAD_COUNT; i++) {
        if (self->gameDataState[i] == 0) {
            continue;
        }
        result = self->gameDataResult[i];
        if (result >= 1) {
            continue;
        }
        switch (self->gameDataState[i]) {
        case 1:
            if (result != -5) {
                self->gameDataState[i] = 3;
                self->gameDataResult[i] = 1;
                Pad_StartWrite(self, i, self->gameDataBuffer[i], self->gameDataSize[i]);
            } else {
                self->gameDataError[i] = result;
                self->gameDataState[i] = 5;
            }
            break;
        case 2:
            if (result == 0) {
                self->gameDataError[i] = result;
                self->gameDataState[i] = 5;
            } else if (result == -2 || result == -3 || result == -4) {
                if (self->gameDataRetry[i] < 3) {
                    self->gameDataRetry[i]++;
                    self->gameDataResult[i] = 1;
                    Pad_StartRead(self, i, self->gameDataBuffer[i], self->gameDataSize[i]);
                } else {
                    self->gameDataError[i] = result;
                    self->gameDataState[i] = 5;
                }
            } else {
                self->gameDataError[i] = result;
                self->gameDataState[i] = 5;
            }
            break;
        case 3:
            if (result == 0) {
                self->gameDataState[i] = 4;
                self->gameDataResult[i] = 1;
                Pad_StartRead(self, i, self->gameDataCheck[i], self->gameDataSize[i]);
            } else if (self->gameDataRetry[i] < 3) {
                self->gameDataRetry[i]++;
                self->gameDataResult[i] = 1;
                Pad_StartWrite(self, i, self->gameDataBuffer[i], self->gameDataSize[i]);
            } else {
                self->gameDataError[i] = result;
                self->gameDataState[i] = 5;
            }
            break;
        case 4:
            if (result == 0) {
                if (memcmp(self->gameDataBuffer[i], self->gameDataCheck[i], self->gameDataSize[i]) == 0) {
                    self->gameDataError[i] = result;
                    self->gameDataState[i] = 5;
                } else if (self->gameDataRetry[i] < 3) {
                    self->gameDataRetry[i]++;
                    self->gameDataState[i] = 3;
                    self->gameDataResult[i] = 1;
                    Pad_StartWrite(self, i, self->gameDataBuffer[i], self->gameDataSize[i]);
                } else {
                    self->gameDataError[i] = result;
                    self->gameDataState[i] = 5;
                }
            } else if (self->gameDataRetry[i] < 3) {
                self->gameDataRetry[i]++;
                self->gameDataState[i] = 3;
                self->gameDataResult[i] = 1;
                Pad_StartWrite(self, i, self->gameDataBuffer[i], self->gameDataSize[i]);
            } else {
                self->gameDataError[i] = result;
                self->gameDataState[i] = 5;
            }
            break;
        case 5:
            break;
        }
    }
}
}
#pragma cplusplus reset
