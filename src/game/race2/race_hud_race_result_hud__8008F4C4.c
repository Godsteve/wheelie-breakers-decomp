/* game/race2/race_hud_race_result_hud__8008F4C4.c: RaceResultHud_DrawReward. Belongs to game/race2/race_hud_race_result_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 8008F4C4 size 0xC30 proven: reward list text */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma inline_depth(8)
extern "C" {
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
    const char *helpText[4]; /* 0x8A4 */
    const char *buttonText[4]; /* 0x8B4 */
    const char *rewardLabel[10]; /* 0x8C4 */
    const char *unitText; /* 0x8EC */
    char rewardText[9][0x10]; /* 0x8F0 */
    void *rowLayout[8]; /* 0x980 */
    void *layout9A0; /* 0x9A0 */
    void *buttonLayout[4]; /* 0x9A4 */
    void *layout9B4; /* 0x9B4 */
} ResultHud; /* size 0x9B8 */
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
/* one text field of a layout file */
struct CTextPane {
    Vec3f pos; /* 0x0 */
    Vec3f scale; /* 0xC */
    s32 align; /* 0x18 */
    s32 fontSize; /* 0x1C */
    char name[0x40]; /* 0x20 */
    s32 nameLength; /* 0x60 */
    CTextPane();
}; /* size 0x64 */
extern void *gFontMgr;
void Mtx34_ctor(Mtx34f *self);
void Mtx34_SetTrans(Mtx34f *self, const Vec3f *trans);
void Mtx34_dtor(Mtx34f *self, s32 flags);
void Model_DrawMtx(void *model, void *layer, Mtx34f *mtx, void *scaleVec);
void *CTextPaneSet_GetPane(void *self, u32 index);
f32 CTextPane_DrawText(void *self, const char *text, s32 wrap, u32 color);
f32 FontMgr_GetLineHeight(void *self, s32 kind, s32 fontSize);

/* the reward page: labels on panes 0 to 6, their values on panes 7 to 12 */
void RaceResultHud_DrawReward(ResultHud *self, void *layer) {
    void *fontMgr = gFontMgr;
    Mtx34f mtx;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, (Vec3f *) self->layout9B4);
    Model_DrawMtx(self->rewardModel, layer, &mtx, 0);
    /* Heading, then the first line. */
    CTextPane_DrawText(CTextPaneSet_GetPane(self->layout9B4, 6), self->rewardLabel[0], 0, -1);
    CTextPane_DrawText(CTextPaneSet_GetPane(self->layout9B4, 0), self->rewardLabel[1], 0, -1);
    CTextPane_DrawText(CTextPaneSet_GetPane(self->layout9B4, 7), self->rewardText[0], 0, -1);
    /* Lines 2 to 4 share one text field: a copy of the field is moved down line by line. */
    CTextPane pane = *(CTextPane *) CTextPaneSet_GetPane(self->layout9B4, 1);
    CTextPane_DrawText(&pane, self->rewardLabel[2], 0, -1);
    pane.pos.z += FontMgr_GetLineHeight(fontMgr, 0, pane.fontSize);
    CTextPane_DrawText(&pane, self->rewardLabel[3], 0, -1);
    pane.pos.z += FontMgr_GetLineHeight(fontMgr, 0, pane.fontSize);
    CTextPane_DrawText(&pane, self->rewardLabel[4], 0, -1);
    /* The values of lines 2 to 4. */
    pane = *(CTextPane *) CTextPaneSet_GetPane(self->layout9B4, 8);
    CTextPane_DrawText(&pane, self->rewardText[1], 0, -1);
    pane.pos.z += FontMgr_GetLineHeight(fontMgr, 0, pane.fontSize);
    CTextPane_DrawText(&pane, self->rewardText[2], 0, -1);
    pane.pos.z += FontMgr_GetLineHeight(fontMgr, 0, pane.fontSize);
    CTextPane_DrawText(&pane, self->rewardText[3], 0, -1);
    /* Lines 5 and 6 in the same way. */
    pane = *(CTextPane *) CTextPaneSet_GetPane(self->layout9B4, 2);
    CTextPane_DrawText(&pane, self->rewardLabel[5], 0, -1);
    pane.pos.z += FontMgr_GetLineHeight(fontMgr, 0, pane.fontSize);
    CTextPane_DrawText(&pane, self->rewardLabel[6], 0, -1);
    pane = *(CTextPane *) CTextPaneSet_GetPane(self->layout9B4, 9);
    CTextPane_DrawText(&pane, self->rewardText[4], 0, -1);
    pane.pos.z += FontMgr_GetLineHeight(fontMgr, 0, pane.fontSize);
    CTextPane_DrawText(&pane, self->rewardText[5], 0, -1);
    /* The last three lines have their own fields. */
    CTextPane_DrawText(CTextPaneSet_GetPane(self->layout9B4, 3), self->rewardLabel[7], 0, -1);
    CTextPane_DrawText(CTextPaneSet_GetPane(self->layout9B4, 10), self->rewardText[6], 0, -1);
    CTextPane_DrawText(CTextPaneSet_GetPane(self->layout9B4, 4), self->rewardLabel[8], 0, -1);
    CTextPane_DrawText(CTextPaneSet_GetPane(self->layout9B4, 11), self->rewardText[7], 0, -1);
    CTextPane_DrawText(CTextPaneSet_GetPane(self->layout9B4, 5), self->rewardLabel[9], 0, -1);
    CTextPane_DrawText(CTextPaneSet_GetPane(self->layout9B4, 12), self->rewardText[8], 0, -1);
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
