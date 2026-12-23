/* game/menu/race_race_hud_ranking__800E64B4.c: RaceRankingHud_SetSlot. Belongs to game/menu/race_race_hud_ranking.c, kept apart because its declarations differ from its neighbours'. */
/* 800E64B4 size 0x1E0 tested: slot = racer rank (+3c), character frame and name; caller 80044D28 loops over racers | live: called for 8 slots: rank number, portrait, racer name and Duel Runner name of racer a2 appear in row a1 */
#include "wb/menu.h"

s32 Anm_GetObj(void *arg0);
typedef struct RankingHud {
    /* 0x0 */ u8 unk0_[0x4C];
    /* 0x4C */ void *models[2][8];
    /* 0x8C */ void *anms[2][8][8];
    /* 0x28C */ u8 unk28C_[0x48];
    /* 0x2D4 */ s32 slotUsed[8];
    /* 0x2F4 */ s32 slotState[8];
    /* 0x314 */ s32 slotStyle[8];
    /* 0x334 */ s32 slotRacer[8];
    /* 0x354 */ s32 slotCharacter[8];
    /* 0x374 */ u8 unk374_[0x98];
    /* 0x40C */ const char *slotName[8];
    /* 0x42C */ const char *slotTime[8];
    /* 0x44C */ const char *racerName[16];
    /* 0x48C */ const char *racerTime[16];
} RankingHud;

typedef struct RacerCharacterTable {
    s32 character[16];
} RacerCharacterTable;

extern RacerCharacterTable lbl_80258AA0;
void Anm_SetFrame(void *self, f32 frame);
void Anm_Restart(void *self);

/* Fills one place of the ranking display with a racer: names, rank number, picture and frame. A negative racer
 * or style hides the place. style selects the set of models, entryAnm the frame (0 to 3 = player 1 to 4, 4 =
 * computer). */
void RaceRankingHud_SetSlot(RankingHud *self, s32 slot, s32 racer, s32 entryAnm, s32 style, s32 characterOffset) {
    if (racer < 0 || style < 0) {
        self->slotState[slot] = 0;
        self->slotUsed[slot] = 0;
    } else {
        /* table from racer number to picture number */
        RacerCharacterTable table = lbl_80258AA0;

    self->slotUsed[slot] = 1;
    self->slotRacer[slot] = racer;
    self->slotCharacter[slot] = table.character[racer];
    self->slotStyle[slot] = style;
    self->slotName[slot] = self->racerName[racer];
    /* name of the Duel Runner */
    self->slotTime[slot] = self->racerTime[racer];
    /* rank number; then the picture, where characterOffset selects another group of pictures */
    Anm_SetFrame(self->anms[style][slot][1], (f32) slot);
    Anm_SetFrame(self->anms[self->slotStyle[slot]][slot][7], (f32) (characterOffset + self->slotCharacter[slot]));
    /* frame for this player */
    Anm_Restart((&self->anms[style][0][0])[entryAnm + slot * 8 + 2]);
    Model_SetAnim(self->models[style][slot], Anm_GetObj((&self->anms[style][0][0])[entryAnm + slot * 8 + 2]));
    }
}
