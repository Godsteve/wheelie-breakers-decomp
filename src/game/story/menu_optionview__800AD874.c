/* game/story/menu_optionview__800AD874.c: OptionTopView_Draw. Belongs to game/story/menu_optionview.c, kept apart because its declarations differ from its neighbours'. */
/* 800AD874 size 0x1B4 tested: draws the models, then texts, button guide; class name invented | live: off: this part of the picture vanishes */
#include "wb/story.h"

extern void *g_padManager;
extern void *gFontMgr;

typedef struct OptionTopView {
    void *models[14]; /* 0x000 */
    u8 unk38[0x7C];
    StoryVec3 modelPos[7]; /* 0x0B4 */
    u8 unk108[0x20];
    s32 ready; /* 0x128 */
    StoryVec3 textPos[10]; /* 0x12C */
    StoryVec3 textSize[10]; /* 0x1A4 */
    s32 fontSize[10]; /* 0x21C */
    s32 textAlign[10]; /* 0x244: 0 left, 2 centre */
    const char *texts[10]; /* 0x26C */
    f32 wideScale; /* 0x294 */
} OptionTopView;

#pragma cplusplus on
extern "C" {
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_Scale(void *mtx, StoryVec3 *scale);
void Mtx34_dtor(void *mtx, s32 flag);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *drawScale);
s32 Pad_HasClassic(void *pads, s32 pad);
f32 FontMgr_Print(void *self, s32 wrap, f32 x, f32 y, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, f32 left, f32 y, f32 right, f32 width, u32 color, s32 fontKind, const char *text);

/* Draws the option list. showHelp switches the button help on; it is off while a page has the focus. */
void OptionTopView_Draw(OptionTopView *self, void *layer, s32 showHelp) {
    if (self->ready) {
        for (s32 i = 0; i < 7; i++) {
            f32 mtx[3][4];
            StoryVec3 scale;

            Mtx34_ctor(mtx);
            /* Put the model in place and narrow it for a 16:9 picture. */
            Mtx34_SetTrans(mtx, &self->modelPos[i]);
            scale.x = self->wideScale;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(mtx, &scale);
            /* Models 5 and 6 are the button help. */
            if (i >= 5) {
                if (showHelp) {
                    /* Two versions of the button help exist: one for the Wii Remote, one for the Classic Controller. */
                    s32 hasClassic = Pad_HasClassic(g_padManager, 0);

                    if (i == 5) {
                        if (!hasClassic) {
                            Model_DrawMtx(self->models[i], layer, mtx, NULL);
                        }
                    } else if (hasClassic) {
                        Model_DrawMtx(self->models[i], layer, mtx, NULL);
                    }
                }
            } else {
                Model_DrawMtx(self->models[i], layer, mtx, NULL);
            }
            Mtx34_dtor(mtx, -1);
        }
    }
    for (s32 i = 0; i < 5; i++) {
        /* Alignment 0 starts at the left edge; 2 centres the text in its box. */
        if (self->textAlign[i] == 0) {
            FontMgr_Print(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textSize[i].x, -1, self->fontSize[i],
                          self->texts[i]);
        } else if (self->textAlign[i] == 2) {
            f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;

            FontMgr_PrintAligned(gFontMgr, 0, left, self->textPos[i].z, left + self->textSize[i].x, self->textSize[i].x, -1,
                                 self->fontSize[i], self->texts[i]);
        }
    }
}
}
#pragma cplusplus reset
