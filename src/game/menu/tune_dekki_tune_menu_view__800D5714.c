/* game/menu/tune_dekki_tune_menu_view__800D5714.c: CDekkiTuneMenuView_Draw. Belongs to game/menu/tune_dekki_tune_menu_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D5714 size 0x23C tested: draws 5 buttons, labels and new mark | live: off: menu gone */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

typedef struct TuneMenuView {
    /* 0x000 */ void *buttonModels[5];
    /* 0x014 */ void *iconModels[5];
    /* 0x028 */ void *anims[5 * 6];
    /* 0x0A0 */ void *res;
    /* 0x0A4 */ u8 unkA4[4];
    /* 0x0A8 */ VEC3 buttonPos[5];
    /* 0x0E4 */ u8 unkE4[0x20];
    /* 0x104 */ s32 visible;
    /* 0x108 */ VEC3 textPos[10];
    /* 0x180 */ VEC3 textSize[10];
    /* 0x1F8 */ s32 fontKind[10];
    /* 0x220 */ s32 textAlign[10]; /* 0 left, 2 centre */
    /* 0x248 */ const char *texts[10]; /* the last five are the help lines */
    /* 0x270 */ VEC3 scale;
    /* 0x27C */ CButtonGuide *buttonGuide;
    /* 0x280 */ void *newMark;
    /* 0x284 */ u8 hasNewCard;
} TuneMenuView;

extern "C" {
extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;
extern void *gFontMgr;
extern const VEC3 lbl_802A6CB0; /* offset of the NEW mark from its text */

void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *mtx, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
f32 FontMgr_Print(void *self, s32 wrap, f32 x, f32 y, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, f32 left, f32 y, f32 right, f32 width, u32 color, s32 fontKind, const char *text);
void CButtonGuide_Draw(CButtonGuide *self);
void CNewMark_SetPos(void *self, const VEC3 *pos);
void CNewMark_Draw(void *self);

/* Draws the deck tuning menu: five buttons, their texts, the button guide if drawGuide is set, and the NEW mark
 * at the second button when there is something new. */
void CDekkiTuneMenuView_Draw(TuneMenuView *self, void *layer, s32 drawGuide) {
    if (self->visible) {
        for (s32 i = 0; i < 5; i++) {
            Mtx34 mtx;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->buttonPos[i]);
            Mtx34_Scale(&mtx, &self->scale);
            Model_DrawMtx(self->buttonModels[i], layer, &mtx, NULL);
            Mtx34_dtor(&mtx, -1);
        }
    }
    for (s32 i = 0; i < 5; i++) {
        if (self->texts[i] == NULL) {
            continue;
        }
        /* 0 left, 2 centred; other alignments are not drawn */
        if (self->textAlign[i] == 0) {
            FontMgr_Print(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textSize[i].x, -1, self->fontKind[i], self->texts[i]);
        } else if (self->textAlign[i] == 2) {
            f32 width = self->textSize[i].x;
            f32 left = self->textPos[i].x - width / 2.0f;

            FontMgr_PrintAligned(gFontMgr, 0, left, self->textPos[i].z, left + width, width, -1, self->fontKind[i], self->texts[i]);
        }
    }
    if (drawGuide) {
        CButtonGuide_Draw(self->buttonGuide);
    }
    /* NEW mark next to the text of button 1 */
    if (self->hasNewCard) {
        s32 x, y, width, height;
        s32 centerX;

        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
        centerX = (x + width) / 2;
        VEC3 pos = self->textPos[1];

        pos += lbl_802A6CB0;
        /* wide screen: squeeze the distance from the middle of the screen */
        if (g_graphics->widescreen) {
            pos.x = self->scale.x * (pos.x - centerX) + centerX;
        }
        CNewMark_SetPos(self->newMark, &pos);
        CNewMark_Draw(self->newMark);
    }
}
}
#pragma cplusplus reset
