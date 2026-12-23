/* game/story/race_racedeckhud_part4.c  0x800C724C-0x800C728C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

M2C_UNK Anm_SetFrame(s32, f32);
void RaceDeckHud_SetDrawnCard(void *arg0, s32 arg1);

/* 800C724C size 0x40 tested: live test: Repeated live: 0, 40 and 90 show Stardust Dragon, Hinotama and Magic Cylinder as the large drawn card. Note: RaceDeckHud_SetState must be 7 for this; 6 switches the picture off. | was RaceD */
void RaceDeckHud_SetDrawnCard(void *arg0, s32 arg1) {
    Anm_SetFrame(M2C_FIELD(arg0, s32 *, 0x44), (f32) arg1);
}
