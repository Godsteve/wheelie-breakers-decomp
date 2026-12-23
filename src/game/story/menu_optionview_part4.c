/* game/story/menu_optionview_part4.c  0x800AE594-0x800AE7B0. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void OptionSoundView_Update(void);

/* 800AE594 size 0x4 likely: per-frame step called by the ctrl; class name invented | live: ran only where expected */
void OptionSoundView_Update(void) {

}

/* 800AE598 size 0x218 tested: draws the models, then texts, button guide; class name invented | live: off: this part of the picture vanishes */
extern void *g_padManager;
extern void *gFontMgr;

typedef struct OptionSoundView {
    void *models[6]; /* 0x000 */
    u8 unk18[0x18];
    StoryVec3 modelPos[6]; /* 0x030 */
    u8 unk78[0x48];
    void *volumeModels[6]; /* 0x0C0 */
    StoryVec3 volumePos[3]; /* 0x0D8 */
    u8 unkFC[0x34];
    s32 ready; /* 0x130 */
    StoryVec3 textPos[7]; /* 0x134 */
    StoryVec3 textSize[7]; /* 0x188 */
    s32 fontSize[7]; /* 0x1DC */
    s32 textAlign[7]; /* 0x1F8: 0 left, 2 centre */
    const char *texts[7]; /* 0x214 */
    u8 showHelp; /* 0x230 */
    u8 unk231[0x3];
    f32 wideScale; /* 0x234 */
} OptionSoundView;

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

/* Draws the sound page: buttons, button help, the three volume bars and the texts. */
void OptionSoundView_Draw(OptionSoundView *self, void *layer) {
    if (self->ready) {
        for (s32 i = 0; i < 6; i++) {
            f32 mtx[3][4];
            StoryVec3 scale;

            Mtx34_ctor(mtx);
            /* Put the model in place and narrow it for a 16:9 picture. */
            Mtx34_SetTrans(mtx, &self->modelPos[i]);
            scale.x = self->wideScale;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(mtx, &scale);
            if (i < 4) {
                Model_DrawMtx(self->models[i], layer, mtx, NULL);
            /* Models 4 and 5 are the button help. */
            } else if (self->showHelp) {
                /* Two versions of the button help exist: one for the Wii Remote, one for the Classic Controller. */
                s32 hasClassic = Pad_HasClassic(g_padManager, 0);

                if ((i == 4 && !hasClassic) || (i != 4 && hasClassic)) {
                    Model_DrawMtx(self->models[i], layer, mtx, NULL);
                }
            }
            Mtx34_dtor(mtx, -1);
        }
        for (s32 i = 0; i < 3; i++) {
            f32 mtx[3][4];
            StoryVec3 scale;

            Mtx34_ctor(mtx);
            /* The volume bars. */
            Mtx34_SetTrans(mtx, &self->volumePos[i]);
            scale.x = self->wideScale;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(mtx, &scale);
            Model_DrawMtx(self->volumeModels[i], layer, mtx, NULL);
            Mtx34_dtor(mtx, -1);
        }
        for (s32 i = 0; i < 4; i++) {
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
