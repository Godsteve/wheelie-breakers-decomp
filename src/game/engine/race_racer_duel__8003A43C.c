/* game/engine/race_racer_duel__8003A43C.c: RacerDuel_UpdateHandHud. Belongs to game/engine/race_racer_duel.c, kept apart because its declarations differ from its neighbours'. */
/* 8003A43C size 0x194 tested: hand slots on the HUD | live: off: the hand stays bright when it cannot be used, on: it turns dark */
#include "wb/engine.h"

typedef struct RaceHud { void *unk0; void *cardHuds[8]; } RaceHud;
void RaceCardHud_SetHandCardState(void *hud, s32 slot, s32 state);

/* Shows on the display which hand cards can be played. Only changes are sent; the bits 0x7000000 remember what
 * is shown now. */
void RacerDuel_UpdateHandHud(RacerDuel *self, RaceHud *raceHud) {
    void *hud = raceHud->cardHuds[self->racer->index];
    s32 i;

    for (i = 0; i < self->handCount; i++) {
        u32 flags = self->handFlags[i];

        if (self->handState[i] != 0) {
            continue;
        }
        /* Cannot be played. The upper bits tell why: 0x40000000 hand blocked, 0x10000000 too few counters, 0x20000000 condition not met. */
        if (flags & 1) {
            if (flags & 0x40000000) {
                if (!(flags & 0x4000000)) {
                    /* States 8 and 6 darken the card in two ways; probably 8 = blocked and 6 = not usable. */
                    RaceCardHud_SetHandCardState(hud, i, 8);
                    self->handFlags[i] |= 0x4000000;
                    self->handFlags[i] &= ~0x3000000;
                }
            } else if (flags & 0x10000000) {
                if (!(flags & 0x1000000)) {
                    RaceCardHud_SetHandCardState(hud, i, 6);
                    self->handFlags[i] |= 0x1000000;
                    self->handFlags[i] &= ~0x6000000;
                }
            } else if (flags & 0x20000000) {
                if (!(flags & 0x2000000)) {
                    RaceCardHud_SetHandCardState(hud, i, 6);
                    self->handFlags[i] |= 0x2000000;
                    self->handFlags[i] &= ~0x5000000;
                }
            }
        } else {
            /* Usable again: 7 ends state 6 and 9 ends state 8. */
            if (flags & 0x1000000) {
                RaceCardHud_SetHandCardState(hud, i, 7);
                self->handFlags[i] &= ~0x7000000;
            } else if (flags & 0x2000000) {
                RaceCardHud_SetHandCardState(hud, i, 7);
                self->handFlags[i] &= ~0x7000000;
            } else if (flags & 0x4000000) {
                RaceCardHud_SetHandCardState(hud, i, 9);
                self->handFlags[i] &= ~0x7000000;
            }
        }
    }
}
