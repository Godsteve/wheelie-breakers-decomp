/* game/race1/race_race_manager_2.c  0x80040CE0-0x80040D90. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void RaceClearedHud_SetVisible(void *arg0, s32 arg1);
void RaceManager_OnTutorialGoal(RaceManager *self);
void RaceManager_OnTutorialTimeOver(void);
void Racer_StartDown(void *arg0, s32 arg1);

/* 80040CE0 size 0xAC tested: sets state 0xB (tutorial step cleared), timer 60, hides HUD parts | live: tutrun: switched off, state stays 6 past the goal; on, state 11 */
void RaceManager_OnTutorialGoal(RaceManager *self) {
    Racer_StartDown(self->racers[0], 1);
    self->state = 0xB;
    self->timer = 0x3C;
    RaceClearedHud_SetVisible(self->hud->part80, 1);
    M2C_FIELD(self->hud->card[0], s32 *, 0x478) = 0;
    M2C_FIELD(self->hud->gauge[0], s32 *, 0x110) = 0;
    M2C_FIELD(self->hud->life[0], s32 *, 0xC0) = 0;
    M2C_FIELD(self->hud->monster[0], s32 *, 0xAC) = 0;
    M2C_FIELD(self->hud->deck[0], s32 *, 0x4C) = 0;
    M2C_FIELD(self->hud->status[0], s32 *, 0x24) = 0;
    M2C_FIELD(self->hud->part8C, s32 *, 0xCC) = 0;
}

/* 80040D8C size 0x4 tested: empty function called when the tutorial frame counter passes the step time limit | live: tutorial frame counter set over the step limit: called every frame from UpdateTutorialGoal, not before (empty f */
void RaceManager_OnTutorialTimeOver(void) {

}
