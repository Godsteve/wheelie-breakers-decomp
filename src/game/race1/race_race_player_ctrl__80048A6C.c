/* game/race1/race_race_player_ctrl__80048A6C.c: CRacePlayerCtrl_ReadPad. Belongs to game/race1/race_race_player_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 80048A6C size 0x410 tested: reads the pad through button table 80244CF8, records or plays back | live: off: neither driving nor attack reacts */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
typedef struct RaceInput {
    s8 steer;     /* 0x0 -127 to 127 */
    u16 buttons;  /* 0x2 */
} RaceInput;
extern void *g_padManager;
extern const s32 sControllerButtonTable[2][8]; /* [remote, classic][action] */
RaceInput *ReplayRecorder_GetInput(void *recorder, s32 racerNo);
void ReplayRecorder_RecordInput(void *recorder, s32 racerNo, const RaceInput *input);
s32 Pad_HasClassic(void *manager, s32 padNo);
f32 Pad_GetStickX(void *manager, s32 padNo);
f32 Pad_GetClassicTrigger(void *manager, s32 padNo);
void Pad_GetAccel(RaceVec3 *out, void *manager, s32 padNo);
s32 Pad_IsHoldRaw(void *manager, s32 padNo, u32 buttons);
s32 Pad_IsNotHoldRaw(void *manager, s32 padNo, u32 buttons);
s32 Pad_IsTrigRaw(void *manager, s32 padNo, u32 buttons);
s32 Pad_IsRepeatRaw(void *manager, s32 padNo, u32 buttons);

static inline void *GetPad(void) {
    return g_padManager;
}
/* reads the Wii Remote or the Classic Controller, or the recorded input during a replay */
void CRacePlayerCtrl_ReadPad(CRacePlayerCtrl *self, RaceInput *input, u16 *systemButtons) {
    void *pad;
    s32 classic;
    f32 steer;

    if (self->replay == 1) {
        RaceInput *recorded = ReplayRecorder_GetInput(self->recorder, self->racerNo);

        input->steer = recorded->steer;
        input->buttons = recorded->buttons;
        return;
    }
    pad = GetPad();
    if (self->timer20 > 0) {
        self->timer20--;
    }
    if (self->timer22 > 0) {
        self->timer22--;
    }
    input->steer = 0;
    input->buttons = 0;
    classic = 0;
    if (Pad_HasClassic(pad, self->padNo)) {
        classic = 1;
    }
    if (classic == 0) {
        steer = -Pad_GetStickX(pad, self->padNo);
    } else {
        steer = -Pad_GetClassicTrigger(pad, self->padNo);
        if (Pad_IsHoldRaw(pad, self->padNo, 0x20000)) {
            steer = 1.0f;
        } else if (Pad_IsHoldRaw(pad, self->padNo, 0x80000000)) {
            steer = -1.0f;
        }
    }
    input->steer = 127.0f * steer;
    if (Pad_IsHoldRaw(pad, self->padNo, sControllerButtonTable[classic][0]) && !(self->disabledButtons & 1)) {
        input->buttons |= 1;
    }
    if (Pad_IsHoldRaw(pad, self->padNo, sControllerButtonTable[classic][1]) && !(self->disabledButtons & 2)) {
        input->buttons |= 2;
    }
    if (Pad_IsRepeatRaw(pad, self->padNo, sControllerButtonTable[classic][3])) {
        input->buttons |= 0x10;
        self->timer20 = 0;
        self->timer22 = 0;
    } else if (Pad_IsRepeatRaw(pad, self->padNo, sControllerButtonTable[classic][4])) {
        input->buttons |= 0x20;
        self->timer20 = 0;
        self->timer22 = 0;
    } else if (Pad_IsTrigRaw(pad, self->padNo, sControllerButtonTable[classic][5])) {
        if (!(self->disabledButtons & 8)) {
            input->buttons |= 0x40;
            self->timer20 = 30;
            self->timer22 = 0;
        }
    } else if (Pad_IsTrigRaw(pad, self->padNo, sControllerButtonTable[classic][6])) {
        input->buttons |= 0x80;
        self->timer22 = 30;
        self->timer20 = 0;
    }
    if (Pad_IsTrigRaw(pad, self->padNo, sControllerButtonTable[classic][2])) {
        input->buttons |= 4;
    }
    if (!(self->disabledButtons & 0x20)) {
        if (classic == 0) {
            RaceVec3 accel;

            Pad_GetAccel(&accel, pad, self->padNo);
            if (accel.x > 3.2f) {
                input->buttons |= 0x1008;
            } else if (accel.x < -3.2f) {
                input->buttons |= 8;
                input->buttons &= ~0x1000;
            }
        } else if (Pad_IsTrigRaw(pad, self->padNo, 0x20000000)) {
            input->buttons |= 8;
            input->buttons &= ~0x1000;
        }
    }
    if (self->accelLocked) {
        if (classic == 0) {
            if (Pad_IsNotHoldRaw(pad, self->padNo, sControllerButtonTable[classic][7])) {
                self->accelLocked = 0;
            }
        } else {
            self->accelLocked = 0;
        }
    } else if (Pad_IsHoldRaw(pad, self->padNo, sControllerButtonTable[classic][7]) && !(self->disabledButtons & 0x40)) {
        *systemButtons |= 1;
    }
    ReplayRecorder_RecordInput(self->recorder, self->racerNo, input);
}
}
#pragma cplusplus reset
