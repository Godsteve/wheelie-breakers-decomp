/* game/menu/race_race_hud_ranking__800E6194.c: RaceRankingHud_Update. Belongs to game/menu/race_race_hud_ranking.c, kept apart because its declarations differ from its neighbours'. */
/* 800E6194 size 0x138 tested: steps in/loop anims of 8 slots | live: off: rows are set and visible flag on but no row slides in; on: they slide in one by one */
#include "wb/menu.h"

typedef struct RankingHud {
    /* 0x0 */ u8 unk0_[0x4C];
    /* 0x4C */ void *models[2][8];
    /* 0x8C */ void *anms[2][8][8];
    /* 0x28C */ void *blends[2][8];
    /* 0x2CC */ s32 state;
    /* 0x2D0 */ s32 nextState;
    /* 0x2D4 */ s32 slotUsed[8];
    /* 0x2F4 */ s32 slotState[8];  /* 1: entry animation runs */
    /* 0x314 */ s32 slotStyle[8];  /* first index of models and anms */
} RankingHud;

void Anm_Restart(void *self);
void *Anm_GetObj(void *self);
s32 Anm_IsEnd(void *self);
void Model_SetAnim(void *model, void *anmObj);

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
static inline void StartSlot(RankingHud *self, s32 slot) {
    self->slotState[slot] = 1;
    Anm_Restart(self->anms[self->slotStyle[slot]][slot][0]);
    Model_SetAnim(self->models[self->slotStyle[slot]][slot], Anm_GetObj(self->anms[self->slotStyle[slot]][slot][0]));
}
static inline s32 IsSlotEnd(RankingHud *self, s32 slot) {
    s32 isEnd = 1;

    switch (self->slotState[slot]) {
    case 1:
        isEnd = Anm_IsEnd((&self->anms[self->slotStyle[slot]][0][0])[slot * 8]);
        break;
    }
    return isEnd;
}
static inline void StartSlots(RankingHud *self) {
    s32 i;
        for (i = 0; i < 8; i++) {
            if (self->slotUsed[i]) {
                if (self->slotState[i] != 1) {
                    StartSlot(self, i);
                    return;
                }
                if (!IsSlotEnd(self, i)) {
                    return;
                }
            }
        }
        self->nextState = 2;
}
/* Takes over a new state of the ranking display. In state 1 the places are started (slide in). */
void RaceRankingHud_Update(RankingHud *self) {

    if (self->nextState != 0) {
        self->state = self->nextState;
        self->nextState = 0;
    }
    switch (self->state) {
    case 1:
        StartSlots(self);
        break;
    }
}
