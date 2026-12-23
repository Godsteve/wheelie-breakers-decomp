/* game/race2/race_hud_race_gauge_hud__80087A5C.c: RaceGaugeHud_SetDCounter. Belongs to game/race2/race_hud_race_gauge_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80087A5C size 0x148 proven: lights 0..12 counter lamps */
#include "wb/race2.h"

#pragma use_lmw_stmw off
void *Anm_GetObj(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);
void Model_SetAnim(void *model, void *anmObj);
void Anm_Restart(Anm *anm);
void Anm_SetFrame(Anm *anm, f32 frame);

/* Shows a new number of D counters. The number model changes at once; in the one player layout the lamps go on
 * or off with an animation, one for each counter. */
void RaceGaugeHud_SetDCounter(RaceGaugeHud *self, s32 count) {
    s32 i;
    s32 index;

    if (count != self->counterCount) {
        /* One frame per number. */
        Anm_SetFrame(self->anm90, count);
        Model_SetAnim(self->model40, Anm_GetObj(self->anm90));
        if (count > self->counterCount) {
            if (self->layoutKind == 0) {
                for (i = self->counterCount; i < count; i++) {
                    /* State 1 = switching on; even animation numbers belong to it. */
                    self->counterOn[i] = 1;
                    index = i * 2;
                    Anm_Restart(self->counterAnm[0][index]);
                    Model_SetAnim(self->counterModel[i], Anm_GetObj(self->counterAnm[0][index]));
                }
            }
        } else {
            if (self->layoutKind == 0) {
                for (i = self->counterCount - 1; i >= count; i--) {
                    /* State 2 = switching off; odd animation numbers belong to it. */
                    self->counterOn[i] = 2;
                    index = i * 2 + 1;
                    Anm_Restart(self->counterAnm[0][index]);
                    Model_SetAnim(self->counterModel[i], Anm_GetObj(self->counterAnm[0][index]));
                }
            }
        }
        self->counterCount = count;
    }
}
