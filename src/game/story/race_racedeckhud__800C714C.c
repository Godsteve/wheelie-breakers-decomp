/* game/story/race_racedeckhud__800C714C.c: RaceDeckHud_SetNumber. Belongs to game/story/race_racedeckhud.c, kept apart because its declarations differ from its neighbours'. */
/* 800C714C size 0x100 tested: two digits 0-99; 800396C4 passes player +82 minus +84 | live: called with 57: 57 cards left shown */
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
} DeckHud;

/* Shows a number on the two digits of the deck display. It is kept between 0 and 99. */
void RaceDeckHud_SetNumber(DeckHud *self, s32 number) {
    if (number > 99) {
        number = 99;
    } else if (number < 0) {
        number = 0;
    }
    /* The frame of a digit animation is the digit: tens first, then ones. */
    Anm_SetFrame(self->digitAnims[0], number / 10);
    Model_SetAnim(self->digitModels[0], Anm_GetObj(self->digitAnims[0]));
    Anm_SetFrame(self->digitAnims[1], number % 10);
    Model_SetAnim(self->digitModels[1], Anm_GetObj(self->digitAnims[1]));
}
