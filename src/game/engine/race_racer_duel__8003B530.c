/* game/engine/race_racer_duel__8003B530.c: RacerDuel_UpdateActivationHud. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003B530 size 0xD4 proven: uses 414 and 418 */
#include "wb/engine.h"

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
