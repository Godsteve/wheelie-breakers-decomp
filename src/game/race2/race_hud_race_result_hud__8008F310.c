/* game/race2/race_hud_race_result_hud__8008F310.c: RaceResultHud_DrawRanking. Belongs to game/race2/race_hud_race_result_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 8008F310 size 0x1B4 proven: rows with names, times, points */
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
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_SetTrans(Mtx34 *mtx, Vec3f *trans);
void Mtx34_dtor(Mtx34 *mtx, s32 flags);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *scaleVec);
void Mtx34_Scale(Mtx34 *mtx, Vec3f *scale);
void *CTextPaneSet_GetPane(void *self, u32 index);
f32 CTextPane_DrawText(void *self, const char *text, s32 wrap, u32 color);

/* Draws one ranking page of the result screen: its title and up to 8 rows with name and text. */
void RaceResultHud_DrawRanking(ResultHud *self, void *layer) {
    Mtx34 mtx;
    s32 title;
    s32 i;

    Mtx34_ctor(&mtx);
    /* States 1 to 3, 4 to 6 and 7 to 9 are three ranking pages with their own titles. */
    switch (self->state) {
    case 4:
    case 5:
    case 6:
        title = 1;
        break;
    case 7:
    case 8:
    case 9:
        title = 2;
        break;
    default:
        title = 0;
        break;
    }
    Mtx34_SetTrans(&mtx, &self->titlePos);
    Mtx34_Scale(&mtx, &self->scale);
    Model_DrawMtx(self->titleModel[title], layer, &mtx, 0);
    for (i = 0; i < 8; i++) {
        if (self->rows[i].anmState == 1) {
            Mtx34_SetTrans(&mtx, &self->rowPos[i]);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->rowModel[self->rows[i].plate][i], layer, &mtx, 0);
            /* The texts appear when the row has finished moving in. */
            if (self->rows[i].anmState == 1 && ResultHud_IsRowAnmEnd(self, i) != 0) {
                CTextPane_DrawText(CTextPaneSet_GetPane(self->rowLayout[i], 0), self->rows[i].name, 0, -1);
                CTextPane_DrawText(CTextPaneSet_GetPane(self->rowLayout[i], 1), self->rows[i].text, 0, -1);
            }
        }
    }
    Mtx34_dtor(&mtx, -1);
}
