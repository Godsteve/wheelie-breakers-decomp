/* game/menu/race_race_hud_title_part2.c  0x800E4DEC-0x800E4F14. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void RaceTitleHud_Reset(void);
void RaceTitleHud_SetVisible(void *arg0, s32 arg1);
void RaceTitleHud_Start(void *arg0);
void RaceTitleHud_Update(void);

/* 800E4DEC size 0x4 guess: empty, in HUD reset list | live: ran only where expected */
void RaceTitleHud_Reset(void) {

}

/* 800E4DF0 size 0x14 tested: +8 = 1, visible 0 | live: runs at each restart; called while the title was shown: title gone, +c = 0 */
void RaceTitleHud_Start(void *arg0) {
    M2C_FIELD(arg0, s32 *, 8) = 1;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
}

/* 800E4E04 size 0x4 guess: empty, in HUD update list | live: ran only where expected */
void RaceTitleHud_Update(void) {

}

/* 800E4E08 size 0xE0 proven: model and three text panes */
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_SetTrans(Mtx34 *self, Vec3f *pos);
void Mtx34_Scale(Mtx34 *self, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *option);
void Mtx34_dtor(Mtx34 *self, s32 destroy); /* Mtx34_dtor */
typedef struct RaceTitleHud {
    /* 0x0 */ void *model;
    /* 0x4 */ void *res;
    /* 0x8 */ s32 visible;
    /* 0xC */ s32 enabled;
    /* 0x10 */ Vec3f pos;
    /* 0x1C */ u8 unk1C_[0xC];
    /* 0x28 */ const char *raceName;
    /* 0x2C */ const char *courseName;
    /* 0x30 */ const char *ruleText;
    /* 0x34 */ CTextPaneSet *panes;
} RaceTitleHud;

extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 index);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);

/* Draws the title before a race: the model, then race name, course name and rule. Nothing is drawn unless both
 * visible and enabled are set. */
void RaceTitleHud_Draw(RaceTitleHud *self) {
    if (self->visible && self->enabled) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        Mtx34_SetTrans(&mtx, &self->pos);
        Model_DrawMtx(self->model, layer, &mtx, NULL);
        CTextPane_DrawText(CTextPaneSet_GetPane(self->panes, 1), self->raceName, 0, -1);
        CTextPane_DrawText(CTextPaneSet_GetPane(self->panes, 0), self->courseName, 0, -1);
        CTextPane_DrawText(CTextPaneSet_GetPane(self->panes, 2), self->ruleText, 0, -1);
        Mtx34_dtor(&mtx, -1);
    }
}

/* 800E4EE8 size 0x2C proven: flag +c = 0 or 1 */
void RaceTitleHud_SetVisible(void *arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        M2C_FIELD(arg0, s32 *, 0xC) = 0;
        return;
    case 1:
        M2C_FIELD(arg0, s32 *, 0xC) = 1;
        return;
    }
}
