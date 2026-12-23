/* game/menu/race_race_card_motion__800E24E0.c: CRaceCardMotion_DrawEffects. Belongs to game/menu/race_race_card_motion.c, kept apart because its declarations differ from its neighbours'. */
/* 800E24E0 size 0x70 tested: draws two effects | live: off: effect runs but is invisible */
#include "wb/menu.h"

typedef struct CardMotion {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ void *param;
    /* 0x08 */ void *effects[2];
    /* 0x10 */ u8 unk10[0x4C];
    /* 0x5C */ u8 effectActive[2];
} CardMotion;

void Effect_AddToDraw(void *effect);

/* Adds the active particle effects of a used card to the drawing list of this frame. */
void CRaceCardMotion_DrawEffects(CardMotion *self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (self->effects[i] != NULL && self->effectActive[i]) {
            Effect_AddToDraw(self->effects[i]);
        }
    }
}
