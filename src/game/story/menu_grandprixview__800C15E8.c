/* game/story/menu_grandprixview__800C15E8.c: GrandprixView_Draw. Belongs to game/story/menu_grandprixview.c, kept apart because its declarations differ from its neighbours'. */
/* 800C15E8 size 0x368 tested: draws the models, then texts, button guide; class name invented | live: off: the part of the screen that it draws is gone */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct CNewMark CNewMark;
typedef struct CButtonGuide CButtonGuide;
typedef struct GrandprixView {
    void *models[52];         /* 0x000 */
    void *anims[79];          /* 0x0D0 */
    VEC3 modelPos[52];   /* 0x20C */
    u8 unk47C[0x24];
    s32 cursor;               /* 0x4A0 */
    s32 visible;              /* 0x4A4 */
    VEC3 textPos[8];     /* 0x4A8 */
    VEC3 textSize[8];    /* 0x508 */
    s32 fontSize[8];          /* 0x568 */
    s32 textAlign[8];         /* 0x588: 0 left, 2 centre */
    const char *texts[8];     /* 0x5A8 */
    s32 isCupCleared[4];      /* 0x5C8 */
    s32 isCupOpen[4];         /* 0x5D8 */
    s32 isStageCleared[4][5]; /* 0x5E8 */
    CButtonGuide *buttonGuide;        /* 0x638 */
    f32 wideScale;            /* 0x63C */
    CNewMark *newMarks[4];        /* 0x640 */
    u8 isNew[4];              /* 0x650 */
} GrandprixView;
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, VEC3 *scale);
extern void *gFontMgr;
f32 FontMgr_Print(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, u32 color, f32 left, f32 y, f32 right, f32 width, s32 fontKind, const char *text);
extern s32 lbl_8026EEF8[4]; /* number of races of each cup */
extern const VEC3 lbl_802A6AA0;   /* offset of the new mark from the cup */
void CNewMark_SetPos(CNewMark *self, const VEC3 *pos);
void CNewMark_Draw(CNewMark *self);
void CButtonGuide_Draw(CButtonGuide *self);

static inline const VEC3 &GetModelPos(GrandprixView *self, s32 model) {
    return self->modelPos[model];
}

/* Models: 0 to 3 the cups, 4 to 11 cup cleared or not, 12 to 51 race cleared or not. */
void GrandprixView_Draw(GrandprixView *self, void *layer) {
    if (self->visible) {
        for (s32 cup = 0; cup < 4; cup++) {
            Mtx34 mtx;
            s32 model;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &self->modelPos[cup]);
            Mtx34_Scale(&mtx, &VEC3(self->wideScale, 1.0f, 1.0f));
            Model_DrawMtx(self->models[cup], layer, &mtx, NULL);
            model = !self->isCupCleared[cup] ? 5 + cup * 2 : 4 + cup * 2;
            Mtx34_SetTrans(&mtx, &self->modelPos[model]);
            Mtx34_Scale(&mtx, &VEC3(self->wideScale, 1.0f, 1.0f));
            Model_DrawMtx(self->models[model], layer, &mtx, NULL);
            for (s32 race = 0; race < lbl_8026EEF8[cup]; race++) {
                model = !self->isStageCleared[cup][race] ? 13 + cup * 10 + race * 2 : 12 + cup * 10 + race * 2;
                Mtx34_SetTrans(&mtx, &self->modelPos[model]);
                Mtx34_Scale(&mtx, &VEC3(self->wideScale, 1.0f, 1.0f));
                Model_DrawMtx(self->models[model], layer, &mtx, NULL);
            }
            Mtx34_dtor(&mtx, -1);
        }
    }
    for (s32 mark = 0; mark < 4; mark++) {
        if (self->isCupOpen[mark] && self->isNew[mark]) {
            VEC3 pos = GetModelPos(self, 4 + mark * 2);

            pos += lbl_802A6AA0;
            CNewMark_SetPos(self->newMarks[mark], &pos);
            CNewMark_Draw(self->newMarks[mark]);
        }
    }
    for (s32 text = 0; text < 4; text++) {
        if (self->textAlign[text] == 0) {
            if (self->isCupOpen[text] == 1) {
                FontMgr_Print(gFontMgr, 1, 0xFFFFFFFF, self->textPos[text].x, self->textPos[text].z, self->textSize[text].x, self->fontSize[text], self->texts[text]);
            } else {
                FontMgr_Print(gFontMgr, 1, 0x323232FF, self->textPos[text].x, self->textPos[text].z, self->textSize[text].x, self->fontSize[text], self->texts[text]);
            }
        } else if (self->textAlign[text] == 2) {
            f32 left = self->textPos[text].x - self->textSize[text].x / 2.0f;

            if (self->isCupOpen[text] == 1) {
                FontMgr_PrintAligned(gFontMgr, 0, 0xFFFFFFFF, left, self->textPos[text].z, left + self->textSize[text].x, self->textSize[text].x, self->fontSize[text], self->texts[text]);
            } else {
                FontMgr_PrintAligned(gFontMgr, 0, 0x323232FF, left, self->textPos[text].z, left + self->textSize[text].x, self->textSize[text].x, self->fontSize[text], self->texts[text]);
            }
        }
    }
    CButtonGuide_Draw(self->buttonGuide);
}
}
#pragma cplusplus reset
