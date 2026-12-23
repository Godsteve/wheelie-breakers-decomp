typedef struct RaceHud { u8 unk0[0x88]; void *statusHud; } RaceHud;
void RacerStatusHud_SetFace(void *hud, s32 racerIndex, s32 face);

/* Changes the face of the racer in the status list for 120 frames: happy (1) after an own trap or shot
 * worked, hurt (2) after being hit by a card or a shot. */
void RacerDuel_UpdateActivationHud(RacerDuel *self, RaceHud *raceHud) {
    void *hud = raceHud->statusHud;

    /* Type 1: an own trap or shot worked. */
    if ((u32)self->activationType == 1) {
        if (self->activationTimer == 120) {
            RacerStatusHud_SetFace(hud, self->racerIndex, 1);
        }
        if (--self->activationTimer <= 0) {
            RacerStatusHud_SetFace(hud, self->racerIndex, 0);
            self->activationType = 0;
        }
    /* Type 2: hit by a card or a shot. */
    } else if ((u32)self->activationType == 2) {
        if (self->activationTimer == 120) {
            RacerStatusHud_SetFace(hud, self->racerIndex, 2);
        }
        if (--self->activationTimer <= 0) {
            RacerStatusHud_SetFace(hud, self->racerIndex, 0);
            self->activationType = 0;
        }
    }
}
