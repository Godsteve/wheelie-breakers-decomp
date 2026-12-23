/* game/menu/race_race_pause_menu__800E9E98.c: CRacePauseMenu_Draw. Belongs to game/menu/race_race_pause_menu.c, kept apart because its declarations differ from its neighbours'. */
/* 800E9E98 size 0x5AC proven: window, items, texts, help */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;


typedef struct TextPane {
    /* 0x00 */ VEC3 pos;
    /* 0x0C */ VEC3 scale;
    /* 0x18 */ s32 align;
    /* 0x1C */ s32 fontSize; /* index */
    /* 0x20 */ char name[0x40];
    /* 0x60 */ s32 nameLength;
} TextPane; /* CTextPane with the vector class; its copy goes member by member */

typedef struct PauseMenu {
    /* 0x000 */ u8 unk0[0x28];
    /* 0x028 */ void *baseModels[2];    /* remote, classic controller */
    /* 0x030 */ u8 unk30[8];
    /* 0x038 */ void *helpModels[2];    /* second page, first page */
    /* 0x040 */ u8 unk40[8];
    /* 0x048 */ void *classicHelpModels[2];
    /* 0x050 */ void *infoModel;
    /* 0x054 */ void *titleModel;
    /* 0x058 */ void *noteModel;
    /* 0x05C */ void *buttonModels[5];
    /* 0x070 */ u8 unk70[0x6C];
    /* 0x0DC */ s32 visible;
    /* 0x0E0 */ s32 state;              /* 1 menu, 2 and 3 help pages, 4 end */
    /* 0x0E4 */ s32 cursor;
    /* 0x0E8 */ s32 buttonCount;
    /* 0x0EC */ u8 unkEC[0xC];
    /* 0x0F8 */ VEC3 basePos;
    /* 0x104 */ VEC3 helpPos;
    /* 0x110 */ VEC3 infoPos;
    /* 0x11C */ VEC3 titlePos;
    /* 0x128 */ VEC3 notePos;
    /* 0x134 */ VEC3 buttonPos[4];
    /* 0x164 */ VEC3 scale;
    /* 0x170 */ const char *titleText;
    /* 0x174 */ const char *infoTexts[4];   /* one per button */
    /* 0x184 */ const char *buttonTexts[4];
    /* 0x194 */ const char *noteTexts[4];
    /* 0x1A4 */ u8 unk1A4[0x48];
    /* 0x1EC */ CTextPaneSet *titlePanes;
    /* 0x1F0 */ CTextPaneSet *infoPanes;
    /* 0x1F4 */ CTextPaneSet *buttonPanes[4];
    /* 0x204 */ CTextPaneSet *notePanes;
    /* 0x208 */ s32 pad;
} PauseMenu;

extern "C" {
extern void *g_sceneManager;
extern void *g_padManager;
extern void *gFontMgr;

void *SceneManager_GetLayer(void *self, s32 layer);
s32 Pad_HasClassic(void *self, s32 pad);
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *mtx, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
TextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
f32 CTextPane_DrawText(TextPane *self, const char *text, s32 wrap, u32 color);
f32 FontMgr_GetNextLineY(void *self); /* y below the text that was drawn last */

/* Draws the pause menu or its help pages. States 1 and 4 show the menu entries with title and description,
 * states 2 and 3 a picture with four lines of text; for state 3 these are the message of the tutorial step. */
void CRacePauseMenu_Draw(PauseMenu *self) {
    if (!self->visible) {
        return;
    }
    if (self->state == 1 || self->state == 4) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        Mtx34_SetTrans(&mtx, &self->basePos);
        Mtx34_Scale(&mtx, &self->scale);
        /* the base picture differs for the Classic Controller */
        if (!Pad_HasClassic(g_padManager, self->pad)) {
            Model_DrawMtx(self->baseModels[0], layer, &mtx, NULL);
        } else {
            Model_DrawMtx(self->baseModels[1], layer, &mtx, NULL);
        }
        /* description of the entry at the cursor */
        Mtx34_SetTrans(&mtx, &self->infoPos);
        Model_DrawMtx(self->infoModel, layer, &mtx, NULL);
        CTextPane_DrawText(CTextPaneSet_GetPane(self->infoPanes, 0), self->infoTexts[self->cursor], 0, -1);
        /* title */
        Mtx34_SetTrans(&mtx, &self->titlePos);
        Model_DrawMtx(self->titleModel, layer, &mtx, NULL);
        CTextPane_DrawText(CTextPaneSet_GetPane(self->titlePanes, 0), self->titleText, 0, -1);
        /* menu entries */
        for (s32 i = 0; i < self->buttonCount; i++) {
            Mtx34_SetTrans(&mtx, &self->buttonPos[i]);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->buttonModels[i], layer, &mtx, NULL);
            CTextPane_DrawText(CTextPaneSet_GetPane(self->buttonPanes[i], 0), self->buttonTexts[i], 0, -1);
        }
        Mtx34_dtor(&mtx, -1);
    }
    /* help page: a picture chosen by the kind of controller and four lines of text */
    if (self->state == 2 || self->state == 3) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
        void *fontMgr = gFontMgr;
        TextPane pane = *CTextPaneSet_GetPane(self->notePanes, 0);
        Mtx34 mtx;

        Mtx34_ctor(&mtx);

        /* extra line distance for each font size */
        s32 lineHeights[4] = {18, 24, 36, 0}; /* per font size */

        Mtx34_SetTrans(&mtx, &self->helpPos);
        Mtx34_Scale(&mtx, &self->scale);
        if (self->state == 2) {
            if (!Pad_HasClassic(g_padManager, self->pad)) {
                Model_DrawMtx(self->helpModels[1], layer, &mtx, NULL);
            } else {
                Model_DrawMtx(self->classicHelpModels[1], layer, &mtx, NULL);
            }
        } else {
            if (!Pad_HasClassic(g_padManager, self->pad)) {
                Model_DrawMtx(self->helpModels[0], layer, &mtx, NULL);
            } else {
                Model_DrawMtx(self->classicHelpModels[0], layer, &mtx, NULL);
            }
        }
        Mtx34_SetTrans(&mtx, &self->notePos);
        Model_DrawMtx(self->noteModel, layer, &mtx, NULL);
        for (s32 i = 0; i < 4; i++) {
            CTextPane_DrawText(&pane, self->noteTexts[i], 1, -1);
            /* the next text starts below this one; pane is a copy, so the layout stays as it was */
            pane.pos.z = lineHeights[pane.fontSize] + FontMgr_GetNextLineY(fontMgr);
        }
        Mtx34_dtor(&mtx, -1);
    }
}
}
#pragma cplusplus reset
