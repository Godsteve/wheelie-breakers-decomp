void Racer_Update(void *racer, RaceCollision *collision, s32 a, s32 b);
void RaceCollision_Resolve(RaceCollision *self);
typedef struct RacePauseMenu { u8 unk0[0xE0]; s32 state; } RacePauseMenu;

/* Runs the race world while a tutorial message is on the screen. When the message window has closed, the race
 * goes on and both racers may drive again. */
void RaceManager_UpdateTutorialMessage(RaceManager *self) {
    s32 i;
    s32 player;

    RaceCollision_Clear(self->collision);
    for (i = 0; i < self->racerCount; i++) {
        Racer_Update(self->racers[i], self->collision, 0, 1);
    }
    RaceCollision_Resolve(self->collision);
    for (i = 0; i < self->cameraCount; i++) {
        RaceCamera_Update(self->cameras[i]);
    }
    RaceHud_Update(self->hud);
    /* State 5 = the window has closed. State 6 of the race = racing. */
    if (((RacePauseMenu *)self->hud->part90)->state == 5) {
        self->state = 6;
        RacerStatusHud_SetVisible(self->hud->racerStatus, 0, 0);
        for (player = 0; player < 2; player++) {
            Racer_SetControlEnabled(self->racers[player], 1);
            Racer_Unlock(self->racers[player]);
        }
    }
}
