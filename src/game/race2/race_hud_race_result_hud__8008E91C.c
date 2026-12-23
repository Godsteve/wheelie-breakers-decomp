/* game/race2/race_hud_race_result_hud__8008E91C.c: RaceResultHud_Start. Belongs to game/race2/race_hud_race_result_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 8008E91C size 0x8C tested: container Start | live: restart with +0x784 = 0 and function off (9 others off too): stays 0; on: 1 */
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
    Anm *rowAnm[2][8][8]; /* 0xCC plate, row, animation */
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
/* Puts the result screen into its start state: visible, all rows empty, no menu. */
void RaceResultHud_Start(ResultHud *self) {
    s32 i;

    self->visible = 1;
    self->state = 0;
    self->nextState = 0;
    for (i = 0; i < 8; i++) {
        self->rows[i].used = 0;
        self->rows[i].anmState = 0;
    }
    self->menuOpen = 0;
    self->unk77C = -1;
    self->cursor = -1;
    for (i = 0; i < 9; i++) {
        /* Clears the first byte of 9 entries of 0x10 bytes, probably the reward lines. */
        *((u8 *) self + 0x8F0 + i * 0x10) = 0;
    }
}
