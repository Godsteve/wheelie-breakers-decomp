/* game/story/menu_optionview_2__800B60BC.c: OptionDsLinkView_Draw. Belongs to game/story/menu_optionview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800B60BC size 0x43C tested: draws the models, then texts, button guide; texts "WCS 2009" Link-up, waiting for a Nintendo DS; class name invented | live: off: this part of the picture vanishes */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct OptionDsLinkView {
    void *models[7];            /* 0x000 */
    s32 unk1C[2];
    VEC3 modelPos[7];           /* 0x024 */
    s32 unk78[2];
    s32 state;                  /* 0x080 */
    VEC3 textPos[5];            /* 0x084 */
    VEC3 textSize[5];           /* 0x0C0 */
    s32 textFont[5];            /* 0x0FC */
    s32 textAlign[5];           /* 0x110: 0 left, 2 centre */
    const char *texts[5];       /* 0x124: title, one message per state, result */
    s32 unk138[3];
    u8 showHelp;                /* 0x144 */
    f32 modelScale;             /* 0x148 */
} OptionDsLinkView;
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

static inline void OptionDsLinkView_DrawText(OptionDsLinkView *self, s32 i, s32 text) {
    if (self->textAlign[i] == 0) {
        FontMgr_Print(gFontMgr, 1, 0xFFFFFFFF, self->textPos[i].x, self->textPos[i].z, self->textSize[i].x, self->textFont[i], self->texts[text]);
    } else if (self->textAlign[i] == 2) {
        f32 width = self->textSize[i].x;
        f32 left = self->textPos[i].x - width / 2.0f;

        FontMgr_PrintAligned(gFontMgr, 1, 0xFFFFFFFF, left, self->textPos[i].z, left + width, width, self->textFont[i], self->texts[text]);
    }
}
static inline void OptionDsLinkView_DrawModel(OptionDsLinkView *self, s32 i, void *layer, Mtx34 *mtx) {
    Mtx34_SetTrans(mtx, &self->modelPos[i]);
    Mtx34_Scale(mtx, &VEC3(self->modelScale, 1.0f, 1.0f));
    Model_DrawMtx(self->models[i], layer, mtx, NULL);
}

/* Draws the DS link page. The state decides which message and which picture are shown: 0 ask to press A, 1
 * waiting, 2 success. */
void OptionDsLinkView_Draw(OptionDsLinkView *self, void *layer) {
    Mtx34 mtx;

    Mtx34_ctor(&mtx);
    /* The window and the heading are always there. */
    OptionDsLinkView_DrawModel(self, 0, layer, &mtx);
    OptionDsLinkView_DrawText(self, 1, 0);
    /* The second number is the place of the text, the third one the text itself. */
    switch (self->state) {
    case 0:
        OptionDsLinkView_DrawText(self, 0, 1);
        break;
    case 1:
        OptionDsLinkView_DrawText(self, 0, 2);
        OptionDsLinkView_DrawModel(self, 1, layer, &mtx);
        break;
    case 2:
        OptionDsLinkView_DrawText(self, 0, 3);
        OptionDsLinkView_DrawText(self, 2, 4);
        OptionDsLinkView_DrawModel(self, 2, layer, &mtx);
        break;
    }
    if (self->showHelp) {
        s32 hasClassic = Pad_HasClassic(g_padManager, 0);

        /* the button guide depends on the controller */
        if (self->state != 2) {
            /* Help models 5 and 6 are used before the success message, 3 and 4 with it. The first of each pair is for the Wii Remote, the second for the Classic Controller. */
            s32 guide = 5; if (hasClassic) { guide = 6; } OptionDsLinkView_DrawModel(self, guide, layer, &mtx);
        } else {
            s32 guide = 3; if (hasClassic) { guide = 4; } OptionDsLinkView_DrawModel(self, guide, layer, &mtx);
        }
    }
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
