/* game/engine/race_race_camera_part3.c  0x80031E30-0x80031ED8. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CRaceCameraBase_UpdateStageArea(void *arg0);
void RaceCamera_PreDraw(s32 *arg0);
void RaceCamera_SetBehindTurnsFast(RaceCamera *self, s8 arg1);
void RaceCamera_SetLookBack(RaceCamera *self, s32 arg1, s32 arg2);
void fn_80124C00(void *arg0, s32 arg1);

/* 80031E30 size 0x8 guess: called through the scene pre-draw callback, 80071F84 | live: ran only where expected */
void RaceCamera_PreDraw(s32 *arg0) {
    CRaceCameraBase_UpdateStageArea((void *) *arg0);
}

/* 80031E38 size 0x8C proven: switches mode 6 (Back) and 0 */
void RaceCamera_SetLookBack(RaceCamera *self, s32 arg1, s32 arg2) {
    s32 temp_r0;

    temp_r0 = self->mode;
    if ((temp_r0 == 0) || (temp_r0 == 6)) {
        if (arg1 != 0) {
            if ((s32) self->lookBack == 0) {
                self->requestedMode = 6;
            }
            fn_80124C00(self->back, arg2);
        } else if ((s32) self->lookBack != 0) {
            self->requestedMode = 0;
        }
        self->lookBack = (u8) arg1;
    }
}

/* 80031EC4 size 0x14 tested: live test: Code: +BD selects the faster turn formula (0.1/0.05/0.7 against 0.06/0.025/0.6) and skips following the velocity when the angle is large. | was RaceCamera_SetBehindFlagBD */
void RaceCamera_SetBehindTurnsFast(RaceCamera *self, s8 arg1) {
    void *temp_r3;

    temp_r3 = self->behind;
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, s8 *, 0xBD) = arg1;
    }
}
