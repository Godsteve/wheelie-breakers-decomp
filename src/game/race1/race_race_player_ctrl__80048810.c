/* game/race1/race_race_player_ctrl__80048810.c: CRacePlayerCtrl_ApplyDrive. Belongs to game/race1/race_race_player_ctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 80048810 size 0x188 tested: turns the input record into steer, throttle and brake of the racer | live: off: accel and steering 0 with b/left held, attack button still works */
#include "wb/race1.h"

typedef struct BikeInput {
    /* 0x0 */ f32 accel;
    /* 0x4 */ f32 brake;
    /* 0x8 */ f32 steer;
    /* 0xC */ u8 reverse;
} BikeInput;
typedef struct PlayerCtrl {
    u8 unk0[0x24];
    /* 0x24 */ u8 brakeReleased;
} PlayerCtrl;
extern u8 lbl_803B1F0C;
f32 Racer_GetForwardSpeed(void *racer);

/* Turns the recorded buttons of one frame into gas, brake and steering for the bike. Bits: 1 gas, 2 brake, 8
 * turn around. driveFlags bit 0 = look back. */
void CRacePlayerCtrl_ApplyDrive(PlayerCtrl *self, void *racer, InputRecord *record, u32 driveFlags) {
    BikeInput input;

    input.accel = 0.0f;
    if (record->buttons & 1) {
        input.accel = 1.0f;
    }
    input.reverse = 0;
    input.brake = 0.0f;
    /* The brake button becomes reverse when the bike stands, the button was let go before, and no gas is given. */
    if (record->buttons & 2) {
        if (Racer_GetForwardSpeed(racer) < 1.0f && self->brakeReleased && input.accel == 0.0f) {
            input.reverse = 1;
        } else {
            input.brake = 1.0f;
            self->brakeReleased = 0;
        }
    } else {
        self->brakeReleased = 1;
    }
    /* The recording holds steering as -127 to 127. */
    input.steer = record->steer / 127.0f;
    /* Test switch: always full gas straight ahead. */
    if (lbl_803B1F0C) {
        input.steer = 0.0f;
        input.reverse = 0;
        input.accel = 1.0f;
        input.brake = 0.0f;
    }
    Racer_SetInput(racer, &input);
    /* Half turn; bit 0x1000 chooses the side. */
    if (record->buttons & 8) {
        s32 direction = 1;

        if (record->buttons & 0x1000) {
            direction = 0;
        }
        Racer_ToggleBackward(racer, direction);
    }
    if (driveFlags & 1) {
        /* Flag 0x1000 = looking back. */
        Racer_SetFlags(racer, 0x1000);
    } else {
        Racer_ClearFlags(racer, 0x1000);
    }
}
