/* game/race2/race_hud_race_result_hud__8008E9A8.c: RaceResultHud_Update. Belongs to game/race2/race_hud_race_result_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 8008E9A8 size 0x5CC proven: states 0..15 (jump table 80269040) */
#include "wb/race2.h"

/* RaceResultHud with the row and button animations as arrays */
typedef struct ResultRow {
    u8 used; /* 0x0 */
    s8 anmState; /* 0x1 0 in, 1 waiting, 2 out */
    s8 rank; /* 0x2 */
    s8 rankFrame; /* 0x3 */
    s8 racer; /* 0x4 */
    s8 plate; /* 0x5 which of the two row plates */
    s8 unk6[2]; /* 0x6 */
    s32 unk8; /* 0x8 */
    f32 time; /* 0xC */
    f32 points; /* 0x10 */
    f32 addPoints; /* 0x14 */
    char timeText[0x20]; /* 0x18 */
    char pointsText[0x20]; /* 0x38 */
    char totalText[0x20]; /* 0x58 */
    const char *text; /* 0x78 */
    void *name; /* 0x7C */
} ResultRow; /* size 0x80 */
typedef struct ResultHud {
    void *file0[3]; /* 0x0 */
    void *fileC[4]; /* 0xC */
    void *file1C[2][8]; /* 0x1C */
    void *unk5C; /* 0x5C */
    void *titleModel[3]; /* 0x60 */
    void *rowModel[2][8]; /* 0x6C */
    void *modelAC[3]; /* 0xAC */
    void *buttonModel[4]; /* 0xB8 */
    void *rewardModel; /* 0xC8 */
    Anm *rowAnm[2][64]; /* 0xCC plate, row * 8 + animation */
    Anm *anm2CC; /* 0x2CC */
    Anm *buttonAnm[4][6]; /* 0x2D0 */
    void *rowBlend[2][8]; /* 0x330 */
    ResultRow rows[8]; /* 0x370 */
    s32 state; /* 0x770 */
    s32 nextState; /* 0x774 */
    s32 menuOpen; /* 0x778 */
    s32 menuResult; /* 0x77C -1 at open, then what the chosen button does */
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
    const char *text858; /* 0x858 */
    const char *text85C; /* 0x85C */
    const char *text860; /* 0x860 */
    void *racerNames[8]; /* 0x864 */
    void *unk884[8]; /* 0x884 */
    void *helpText[4]; /* 0x8A4 */
    void *buttonText[4]; /* 0x8B4 */
    void *rewardLabel[10]; /* 0x8C4 */
    void *unitText; /* 0x8EC */
    char rewardText[9][0x10]; /* 0x8F0 */
    void *rowLayout[8]; /* 0x980 */
    void *layout9A0; /* 0x9A0 */
    void *buttonLayout[4]; /* 0x9A4 */
    void *layout9B4; /* 0x9B4 */
} ResultHud; /* size 0x9B8 */
#define PAD_BUTTON_A 0x800
extern void *g_padManager;
extern s32 lbl_80269000[4][4]; /* what each button does, for each mode */
s32 Pad_IsTrigAny(void *padManager, u32 buttons);
s32 Anm_IsEnd(Anm *anm);
void Anm_Restart(Anm *anm);
void *Anm_GetObj(Anm *anm);
void Model_SetAnim(void *model, void *anmObj);
void RaceResultHud_UpdateRowsOut(ResultHud *self);
void RaceResultHud_UpdateRowsOutFinal(ResultHud *self);
void RaceResultHud_SortByTotalPoints(ResultHud *self);
void RaceResultHud_SetMenuState(ResultHud *self, s32 button, s32 state);
void RaceResultHud_UpdateMenu(ResultHud *self);

#pragma dont_inline off
#pragma inline_depth(8)
static inline void ResultHud_ShowRow(ResultHud *self, s32 row, const char *text) {
    self->rows[row].text = text;
    self->rows[row].anmState = 1;
    Anm_Restart(self->rowAnm[self->rows[row].plate][row * 8]);
    Model_SetAnim(self->rowModel[self->rows[row].plate][row], Anm_GetObj(self->rowAnm[self->rows[row].plate][row * 8]));
}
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
static inline s32 ResultHud_IsCursorAnmEnd(ResultHud *self, s32 anm) {
    s32 isEnd = 0;

    if (self->cursor >= 0 && self->buttonModel[self->cursor] != NULL) {
        isEnd = Anm_IsEnd(self->buttonAnm[self->cursor][anm]);
    }
    return isEnd;
}

/*
 * 1 rows in with the times, 3 hidden, 4 in with the points, 6 hidden and sorted, 7 in with the totals, 9 hidden,
 * 12 menu in, 13 menu, 14 button chosen. In 2, 5, 8 and 11 the A button goes on.
 */
void RaceResultHud_Update(ResultHud *self) {
    s32 i;

    if (self->nextState != 0) {
        self->state = self->nextState;
        self->nextState = 0;
    }
    switch (self->state) {
    case 0:
        break;
    case 1:
        for (i = 0; i < self->rowCount; i++) {
            if (self->rows[i].used) {
                if (self->rows[i].anmState != 1) {
                    ResultHud_ShowRow(self, i, self->rows[i].timeText);
                    return;
                }
                if (!ResultHud_IsRowAnmEnd(self, i)) {
                    return;
                }
            }
        }
        self->nextState = 2;
        break;
    case 2:
        if (Pad_IsTrigAny(g_padManager, PAD_BUTTON_A)) {
            self->nextState = 3;
        }
        break;
    case 3:
        RaceResultHud_UpdateRowsOut(self);
        break;
    case 4:
        for (i = 0; i < self->rowCount; i++) {
            if (self->rows[i].used) {
                if (self->rows[i].anmState != 1) {
                    ResultHud_ShowRow(self, i, self->rows[i].pointsText);
                    return;
                }
                if (!ResultHud_IsRowAnmEnd(self, i)) {
                    return;
                }
            }
        }
        self->nextState = 5;
        break;
    case 5:
        if (Pad_IsTrigAny(g_padManager, PAD_BUTTON_A)) {
            self->nextState = 6;
        }
        break;
    case 6:
        for (i = 0; i < self->rowCount; i++) {
            if (self->rows[i].used) {
                if (self->rows[i].anmState != 2) {
                    self->rows[i].anmState = 2;
                    return;
                }
                if (!ResultHud_IsRowAnmEnd(self, i)) {
                    return;
                }
            }
        }
        RaceResultHud_SortByTotalPoints(self);
        self->nextState = 7;
        break;
    case 7:
        for (i = 0; i < self->rowCount; i++) {
            if (self->rows[i].used) {
                if (self->rows[i].anmState != 1) {
                    ResultHud_ShowRow(self, i, self->rows[i].totalText);
                    return;
                }
                if (!ResultHud_IsRowAnmEnd(self, i)) {
                    return;
                }
            }
        }
        self->nextState = 8;
        break;
    case 8:
        if (Pad_IsTrigAny(g_padManager, PAD_BUTTON_A)) {
            self->nextState = 9;
        }
        break;
    case 9:
        RaceResultHud_UpdateRowsOutFinal(self);
        break;
    case 10:
        self->nextState = 11;
        break;
    case 11:
        if (Pad_IsTrigAny(g_padManager, PAD_BUTTON_A)) {
            self->nextState = 12;
        }
        break;
    case 12:
        if (self->menuOpen == 0) {
            RaceResultHud_SetMenuState(self, 0, 3);
        } else if (ResultHud_IsCursorAnmEnd(self, 0)) {
            self->nextState = 13;
        }
        break;
    case 13:
        RaceResultHud_UpdateMenu(self);
        break;
    case 14:
        if (ResultHud_IsCursorAnmEnd(self, 4)) {
            self->menuOpen = 0;
            self->menuResult = lbl_80269000[self->mode][self->cursor];
            self->nextState = 15;
        }
        break;
    }
}
