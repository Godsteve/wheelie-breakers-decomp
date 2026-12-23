/* game/race2/race_hud_race_result_hud__8008F004.c: RaceResultHud_UpdateRowsOut. Belongs to game/race2/race_hud_race_result_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 8008F004 size 0x10C tested: plays rows out | live: result screen: result rows play out here */
#include "wb/race2.h"

/* RaceResultHud with the row animations and row positions as arrays */
typedef struct ResultRow {
    u8 used; /* 0x0 */
    s8 anmState; /* 0x1 0 in, 1 waiting, 2 out */
    u8 unk2[3];
    s8 plate; /* 0x5 which of the two row plates */
    u8 unk6[0x72];
    void *text; /* 0x78 */
    void *name; /* 0x7C */
} ResultRow; /* size 0x80 */
typedef struct ResultHud {
    u8 unk0[0x60];
    void *titleModel[3]; /* 0x60 */
    void *rowModel[2][8]; /* 0x6C */
    u8 unkAC[0x20];
    Anm *rowAnm[2][64]; /* 0xCC plate, row * 8 + animation */
    u8 unk2CC[0xA4];
    ResultRow rows[8]; /* 0x370 */
    s32 state; /* 0x770 */
    s32 nextState; /* 0x774 */
    s32 menuOpen; /* 0x778 */
    s32 unk77C; /* 0x77C */
    s32 mode; /* 0x780 1 GP, 2 no ranking */
    s32 visible; /* 0x784 */
    s32 cursor; /* 0x788 */
    s32 buttonCount; /* 0x78C */
    s32 rowCount; /* 0x790 */
    s32 hasReward; /* 0x794 */
    Vec3f titlePos; /* 0x798 */
    Vec3f rowPos[8]; /* 0x7A4 */
    Vec3f pos804; /* 0x804 */
    Vec3f pos810; /* 0x810 */
    Vec3f buttonPos[4]; /* 0x81C */
    Vec3f scale; /* 0x84C */
    u8 unk858[0x128];
    void *rowLayout[8]; /* 0x980 */
} ResultHud;
s32 Anm_IsEnd(Anm *anm);

#pragma dont_inline off
#pragma inline_depth(8)
static inline s32 ResultHud_IsRowAnmEnd(ResultHud *self, s32 row) {
    s32 isEnd = 1;

    switch (self->rows[row].anmState) {
    case 2:
        break;
    case 1:
        isEnd = Anm_IsEnd(self->rowAnm[self->rows[row].plate][row * 8]);
        break;
    }
    return isEnd;
}
/* Hides the rows of the ranking, one per frame. When all are gone, the next state is chosen: reward
 * (10), buttons (12), or in mode 1 a second ranking (4). */
void RaceResultHud_UpdateRowsOut(ResultHud *self) {
    s32 i;

    for (i = 0; i < self->rowCount; i++) {
        if (self->rows[i].used != 0) {
            /* State 2 = hidden, without an animation. Hide this row and go on next frame. */
            if (self->rows[i].anmState != 2) {
                self->rows[i].anmState = 2;
                return;
            }
            if (ResultHud_IsRowAnmEnd(self, i) == 0) {
                return;
            }
        }
    }
    /* All rows are gone. */
    if (self->mode != 1) {
        if (self->hasReward != 0) {
            self->nextState = 10;
        } else {
            self->nextState = 12;
        }
    } else {
        self->nextState = 4;
    }
}
