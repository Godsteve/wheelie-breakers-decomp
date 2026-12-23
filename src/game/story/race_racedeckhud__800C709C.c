/* game/story/race_racedeckhud__800C709C.c: RaceDeckHud_IsAnimEnd. Belongs to game/story/race_racedeckhud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C709C size 0xB0 tested: anim end by part | live: forced value stops or ends the card picture */
#include "wb/story.h"

s32 Anm_IsEnd(void *anm);

typedef struct DeckHudAnims {
    u8 unk0[0x2C];
    void *anims[5];   /* 0x2C */
    u8 unk40[0x14];
    s32 deckState;    /* 0x54 */
    s32 drawState;    /* 0x58 */
    s32 warningState; /* 0x5C */
} DeckHudAnims;

/* Tells whether the animation of a part of the deck display has ended: 1 flash of the deck, 2 Full Hand
 * warning, 3 picture of the drawn card. The answer is also 1 when the part is not shown. */
s32 RaceDeckHud_IsAnimEnd(DeckHudAnims *self, s32 part) {
    s32 isEnd = 1;

    switch (part) {
    /* The deck itself has no animation. */
    case 0:
        isEnd = 1;
        break;
    case 1:
        switch (self->deckState) {
        case 1:
            isEnd = Anm_IsEnd(self->anims[0]);
            break;
        }
        break;
    case 2:
        switch (self->drawState) {
        case 1:
            isEnd = Anm_IsEnd(self->anims[1]);
            break;
        }
        break;
    case 3:
        switch (self->warningState) {
        case 1:
            isEnd = Anm_IsEnd(self->anims[4]);
            break;
        }
        break;
    }
    return isEnd;
}
