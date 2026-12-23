/* game/menu/race_racer_status_hud_4p_part3.c  0x80106918-0x80106A5C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *Anm_GetObj(void *anm);
void Anm_SetFrame(void *anm, f32 frame);
void Model_SetAnim(void *model, void *obj);
void RacerStatusHud4P_SetRacer(RacerStatusHud4P *self, s32 racer, s32 character);
void RacerStatusHud4P_SetRank(RacerStatusHud4P *self, s32 racer, s32 rank);

/* 80106918 size 0xB4 proven: wrapper RacerStatusHud_SetRacer */
/* Switches the panel of a racer on or off in the display for three or four views. character below 0 switches it
 * off; otherwise it is not used, and the panel shows the number of the racer. */
void RacerStatusHud4P_SetRacer(RacerStatusHud4P *self, s32 racer, s32 character) {
    if (racer < 0 || racer >= self->racerCount) {
        return;
    }
    if (character < 0) {
        self->panelOn[racer] = 0;
        return;
    }
    self->panelOn[racer] = 1;
    Anm_SetFrame(self->panelAnims[racer], (f32)racer);
    Model_SetAnim(self->panelModels[racer], Anm_GetObj(self->panelAnims[racer]));
}

/* 801069CC size 0x90 proven: wrapper RacerStatusHud_SetRank */
/* Shows the rank of a racer in the display for three or four views; the rank picks the frame of the animation.
 * Wrong racer numbers are ignored. */
void RacerStatusHud4P_SetRank(RacerStatusHud4P *self, s32 racer, s32 rank) {
    if (racer < 0 || racer >= self->racerCount) {
        return;
    }
    Anm_SetFrame(self->rankAnims[racer], (f32)rank);
    Model_SetAnim(self->rankModels[racer], Anm_GetObj(self->rankAnims[racer]));
}
