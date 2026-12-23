/* game/story/menu_optionview_2__800B4ECC.c: OptionEditView_Draw. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B4ECC size 0x230 tested: draws the models, then texts, button guide; class name invented | live: off: this part of the picture vanishes */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct CNewMark CNewMark;
typedef struct OptionEditView {
    void *models[7];            /* 0x000 */
    s32 unk1C[7];
    VEC3 modelPos[7];           /* 0x038 */
    s32 unk8C[27];
    s32 buttonState[4];         /* 0x0F8 */
    s32 cursor;                 /* 0x108 */
    s32 isReady;                /* 0x10C */
    VEC3 textPos[9];            /* 0x110 */
    VEC3 textSize[9];           /* 0x17C */
    s32 textFont[9];            /* 0x1E8 */
    s32 textAlign[9];           /* 0x20C: 0 left, 2 centre */
    const char *texts[9];       /* 0x230 */
    u8 showHelp;                /* 0x254 */
    f32 modelScale;             /* 0x258 */
    VEC3 newMarkOffset;         /* 0x25C */
    CNewMark *newMarks[2];      /* 0x268: for the last two buttons */
    u8 isNew[2];                /* 0x270 */
} OptionEditView;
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
extern void *g_padManager;
s32 Pad_HasClassic(void *self, s32 pad);
void CNewMark_SetPos(CNewMark *self, const VEC3 *pos);
void CNewMark_Draw(CNewMark *self);

/* Draws the profile edit page: buttons, button help, texts and the NEW marks. */
void OptionEditView_Draw(OptionEditView *self, void *layer) {
    if (self->isReady) {
        for (s32 i = 0; i < 7; i++) {
            Mtx34 mtx;
            Mtx34_ctor(&mtx);
            /* Put the model in place and narrow it for a 16:9 picture. */
            Mtx34_SetTrans(&mtx, &self->modelPos[i]);
            Mtx34_Scale(&mtx, &VEC3(self->modelScale, 1.0f, 1.0f));
            if (i < 5) {
                Model_DrawMtx(self->models[i], layer, &mtx, NULL);
            /* Models 5 and 6 are the button help. */
            } else if (self->showHelp) {
                /* One help model is for the Wii Remote, one for the Classic Controller. */
                s32 hasClassic = Pad_HasClassic(g_padManager, 0);

                if ((i == 5 && !hasClassic) || (i != 5 && hasClassic)) {
                    Model_DrawMtx(self->models[i], layer, &mtx, NULL);
                }
            }
            Mtx34_dtor(&mtx, -1);
        }
        for (s32 i = 0; i < 5; i++) {
            /* Alignment 0 starts at the left edge; 2 centres the text in its box. */
            if (self->textAlign[i] == 0) {
                FontMgr_Print(gFontMgr, 1, 0xFFFFFFFF, self->textPos[i].x, self->textPos[i].z, self->textSize[i].x, self->textFont[i], self->texts[i]);
            } else if (self->textAlign[i] == 2) {
                f32 width = self->textSize[i].x;
                f32 left = self->textPos[i].x - width / 2.0f;

                FontMgr_PrintAligned(gFontMgr, 0, 0xFFFFFFFF, left, self->textPos[i].z, left + width, width, self->textFont[i], self->texts[i]);
            }
        }
    }
    /* The marks belong to buttons 2 (character) and 3 (Duel Runner). */
    for (s32 i = 0, button = 2; button < 4; i++, button++) {
        if (self->isNew[i]) {
            VEC3 pos = self->modelPos[button];

            pos += self->newMarkOffset;
            CNewMark_SetPos(self->newMarks[i], &pos);
            CNewMark_Draw(self->newMarks[i]);
        }
    }
}
}
#pragma cplusplus reset
