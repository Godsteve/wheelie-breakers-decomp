/* game/story/race_racedeckhud__800C6BF4.c: RaceDeckHud_Reset. Belongs to game/story/race_racedeckhud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C6BF4 size 0xC0 tested: initial state | live: call clears the states */
#include "wb/story.h"

void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Model_SetAnim(void *model, void *animObj);
void Anm_SetFrame(void *anm, f32 frame);

typedef struct DeckHud {
    u8 unk0[0x20];
    void *digitModels[2]; /* 0x20: tens, ones */
    u8 unk28[0xC];
    void *digitAnims[2];  /* 0x34 */
    u8 unk3C[0x10];
    s32 unk4C;            /* 0x4C */
    s32 visible;          /* 0x50 */
    s32 deckState;        /* 0x54 */
    s32 drawState;        /* 0x58 */
    s32 warningState;     /* 0x5C */
} DeckHud;

/* Puts the deck display back to its starting state: visible, no effect running, and both digits at 0. */
void RaceDeckHud_Reset(DeckHud *self) {
    s32 digit = 0;

    self->unk4C = 1;
    self->visible = 1;
    self->deckState = 0;
    self->drawState = 0;
    self->warningState = 0;
    Anm_SetFrame(self->digitAnims[0], digit);
    Model_SetAnim(self->digitModels[0], Anm_GetObj(self->digitAnims[0]));
    Anm_SetFrame(self->digitAnims[1], digit);
    Model_SetAnim(self->digitModels[1], Anm_GetObj(self->digitAnims[1]));
}
