typedef struct RacerInput {
    f32 throttle; /* 0x0 */
    f32 steer;    /* 0x4 */
    f32 wheelie;  /* 0x8 */
    u8 buttons;   /* 0xC */
} RacerInput;
s32 Racer_IsControllable(void *racer);
void Racer_SetInput(void *racer, RacerInput *input);
void *RaceManager_GetRacer(void *manager, s32 index);
void *Racer_GetDuel(void *racer);
void RacerDuel_UseHandCard(void *duel, s32 slot, s32 force);

/* Drives a bike in the tutorial. It gives no gas and does not steer; in mode 1 it plays its first hand card as
 * soon as the player has a set card. */
void CRaceTutorialCtrl_Update(CRaceTutorialCtrl *self, void *racer, void *duel) {
    RacerInput input;

    /* No input at all: the bike stands still. */
    input.steer = 0.0f;
    input.buttons = 0;
    input.wheelie = 0.0f;
    input.throttle = 0.0f;
    /* The answer is not used. */
    Racer_IsControllable(racer);
    Racer_SetInput(racer, &input);
    switch (self->mode) {
    case 1:
        /* +CA is the number of set cards of racer 0 (the player), +86 the number of cards in the hand of this racer. */
        if (M2C_FIELD(Racer_GetDuel(RaceManager_GetRacer(self->raceManager, 0)), s16 *, 0xCA) > 0 && M2C_FIELD(duel, s16 *, 0x86) > 0) {
            RacerDuel_UseHandCard(duel, 0, 0);
        }
        break;
    }
}
