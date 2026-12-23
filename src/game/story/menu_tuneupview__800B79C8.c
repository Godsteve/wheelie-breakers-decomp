/* game/story/menu_tuneupview__800B79C8.c: TuneUpView_Draw. Belongs to game/story/menu_tuneupview.c, kept apart because its declarations differ from its neighbours'. */
/* 800B79C8 size 0x210 tested: draws the models, then texts, button guide; class name invented | live: off: this part of the picture vanishes */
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
typedef struct TuneUpScreen {
    void *models[7];            /* 0x000 */
    s32 unk1C[44];
    VEC3 modelPos[7];           /* 0x0CC */
    u8 unk120[0x24];
    s32 isReady;                /* 0x144 */
    VEC3 textPos[12];           /* 0x148 */
    VEC3 textSize[12];          /* 0x1D8 */
    s32 textFont[12];           /* 0x268 */
    s32 textAlign[12];          /* 0x298: 0 left, 2 centre */
    const char *texts[12];      /* 0x2C8 */
    CButtonGuide *buttonGuide;  /* 0x2F8 */
    f32 modelScale;             /* 0x2FC */
    CNewMark *newMarks[3];      /* 0x300 */
    u8 isNew[3];                /* 0x30C */
} TuneUpScreen;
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
extern const VEC3 lbl_802A6A30; /* offset of the new mark from the button */
void CNewMark_SetPos(CNewMark *self, const VEC3 *pos);
void CNewMark_Draw(CNewMark *self);
void CButtonGuide_Draw(CButtonGuide *self);

/* Draws the tune-up menu: six buttons with their texts, the NEW marks and the button guide. */
void TuneUpView_Draw(TuneUpScreen *self, void *layer) {
    if (self->isReady) {
        for (s32 i = 0; i < 7; i++) {
            Mtx34 mtx;

            Mtx34_ctor(&mtx);
            /* Put the model in place and narrow it for a 16:9 picture. */
            Mtx34_SetTrans(&mtx, &self->modelPos[i]);
            Mtx34_Scale(&mtx, &VEC3(self->modelScale, 1.0f, 1.0f));
            /* Model 6 only marks a place; the button guide draws there. */
            if (i != 6) {
                Model_DrawMtx(self->models[i], layer, &mtx, NULL);
            }
            Mtx34_dtor(&mtx, -1);
        }
    }
    for (s32 i = 0; i < 6; i++) {
        /* Alignment 0 starts at the left edge; 2 centres the text in its box. */
        if (self->textAlign[i] == 0) {
            FontMgr_Print(gFontMgr, 1, 0xFFFFFFFF, self->textPos[i].x, self->textPos[i].z, self->textSize[i].x, self->textFont[i], self->texts[i]);
        } else if (self->textAlign[i] == 2) {
            f32 width = self->textSize[i].x;
            f32 left = self->textPos[i].x - width / 2.0f;

            FontMgr_PrintAligned(gFontMgr, 0, 0xFFFFFFFF, left, self->textPos[i].z, left + width, width, self->textFont[i], self->texts[i]);
        }
    }
    {
        /* Deck, Duel Runner and card shop can carry a NEW mark. */
        s32 markedButtons[3] = {0, 1, 4};

        for (s32 i = 0; i < 3; i++) {
            if (self->isNew[i]) {
                VEC3 pos = self->modelPos[markedButtons[i]];

                /* The mark sits 140 to the left of the button. */
                pos += lbl_802A6A30;
                CNewMark_SetPos(self->newMarks[i], &pos);
                CNewMark_Draw(self->newMarks[i]);
            }
        }
    }
    CButtonGuide_Draw(self->buttonGuide);
}
}
#pragma cplusplus reset
