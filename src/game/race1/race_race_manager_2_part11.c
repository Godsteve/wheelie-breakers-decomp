/* game/race1/race_race_manager_2_part11.c  0x80047B8C-0x80047C58. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void RaceManager_HideRacerHud(RaceManager *self, s32 arg1);
void RacerStatusHud_SetVisible(void *arg0, s32 arg1, s32 arg2);

/* 80047B8C size 0xCC tested: hides the HUD parts of one racer | live: off: HUD stays at GOAL */
void RaceManager_HideRacerHud(RaceManager *self, s32 arg1) {
    if (arg1 < (s32) self->humanCount) {
        M2C_FIELD(self->hud->card[arg1], s32 *, 0x478) = 0;
        M2C_FIELD(self->hud->gauge[arg1], s32 *, 0x110) = 0;
        M2C_FIELD(self->hud->life[arg1], s32 *, 0xC0) = 0;
        M2C_FIELD(self->hud->monster[arg1], s32 *, 0xAC) = 0;
        M2C_FIELD(self->hud->deck[arg1], s32 *, 0x4C) = 0;
        M2C_FIELD(self->hud->status[arg1], s32 *, 0x24) = 0;
        if ((s32) self->humanCount == 1) {
            RacerStatusHud_SetVisible(self->hud->racerStatus, arg1, 0);
            M2C_FIELD(self->hud->part8C, s32 *, 0xCC) = 0;
        }
    }
}
