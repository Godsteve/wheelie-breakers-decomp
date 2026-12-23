/* game/story/menu_optionview_2_part2.c  0x800B38C8-0x800B3A6C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"


/* 800B38C8 size 0x1A4 tested: draws the models, then texts, button guide; texts Destiny Draw ON/OFF; class name invented | live: off: this part of the picture vanishes */
extern void *g_padManager;
extern void *gFontMgr;

typedef struct OptionDestinyDrawView {
    void *models[10]; /* 0x000 */
    StoryVec3 modelPos[5]; /* 0x028 */
    u8 unk64[0x48];
    s32 ready; /* 0x0AC */
    StoryVec3 textPos[5]; /* 0x0B0 */
    StoryVec3 textSize[5]; /* 0x0EC */
    s32 fontSize[5]; /* 0x128 */
    s32 textAlign[5]; /* 0x13C: 0 left, 2 centre */
    const char *texts[5]; /* 0x150 */
    u8 showHelp; /* 0x164 */
    u8 unk165[0x3];
    f32 wideScale; /* 0x168 */
} OptionDestinyDrawView;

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

/* Draws the Destiny Draw page: buttons, button help and texts. */
void OptionDestinyDrawView_Draw(OptionDestinyDrawView *self, void *layer) {
    if (self->ready) {
        for (s32 i = 0; i < 5; i++) {
            f32 mtx[3][4];
            StoryVec3 scale;

            Mtx34_ctor(mtx);
            /* Put the model in place and narrow it for a 16:9 picture. */
            Mtx34_SetTrans(mtx, &self->modelPos[i]);
            scale.x = self->wideScale;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(mtx, &scale);
            if (i < 3) {
                Model_DrawMtx(self->models[i], layer, mtx, NULL);
            /* Models 3 and 4 are the button help. */
            } else if (self->showHelp) {
                /* Two versions of the button help exist: one for the Wii Remote, one for the Classic Controller. */
                s32 hasClassic = Pad_HasClassic(g_padManager, 0);

                if ((i == 3 && !hasClassic) || (i != 3 && hasClassic)) {
                    Model_DrawMtx(self->models[i], layer, mtx, NULL);
                }
            }
            Mtx34_dtor(mtx, -1);
        }
        for (s32 i = 0; i < 3; i++) {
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
}
#pragma cplusplus reset
