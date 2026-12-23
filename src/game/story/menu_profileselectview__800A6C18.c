/* game/story/menu_profileselectview__800A6C18.c: ProfileSelectView_Draw. Belongs to game/story/menu_profileselectview.c, kept apart because its declarations differ from its neighbours'. */
/* 800A6C18 size 0x17C tested: draws the models, then texts, button guide; class name invented | live: off: the three buttons vanish */
#include "wb/story.h"

extern void *gFontMgr;

typedef struct ProfileSelectView {
    void *models[8]; /* 0x000 */
    u8 unk20[0x1C];
    StoryVec3 modelPos[4]; /* 0x03C */
    u8 unk6C[0x18];
    s32 ready; /* 0x084 */
    StoryVec3 textPos[6]; /* 0x088 */
    StoryVec3 textSize[6]; /* 0x0D0 */
    s32 fontSize[6]; /* 0x118 */
    s32 textAlign[6]; /* 0x130: 0 left, 2 centre */
    const char *texts[6]; /* 0x148 */
    u8 slotUsed[3]; /* 0x160 */
    u8 unk163[0x1];
    void *buttonGuide; /* 0x164 */
    f32 wideScale; /* 0x168 */
} ProfileSelectView;

#pragma cplusplus on
extern "C" {
void Mtx34_ctor(void *mtx);
void Mtx34_SetTrans(void *mtx, StoryVec3 *trans);
void Mtx34_Scale(void *mtx, StoryVec3 *scale);
void Mtx34_dtor(void *mtx, s32 flag);
void Model_DrawMtx(void *model, void *layer, void *mtx, void *scaleVec);
f32 FontMgr_Print(void *self, s32 wrap, f32 x, f32 y, f32 width, u32 color, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, f32 left, f32 y, f32 right, f32 width, u32 color, s32 fontKind, const char *text);
void CButtonGuide_Draw(void *guide);

/* Draws the profile choice page: 3 buttons, their texts and the button help. */
void ProfileSelectView_Draw(ProfileSelectView *self, void *layer) {
    if (self->ready) {
        for (s32 i = 0; i < 4; i++) {
            /* Number 3 is only the place of the button help. */
            if (i != 3) {
                f32 mtx[3][4];
                StoryVec3 scale;

                Mtx34_ctor(mtx);
                Mtx34_SetTrans(mtx, &self->modelPos[i]);
                scale.x = self->wideScale;
                scale.y = 1.0f;
                scale.z = 1.0f;
                Mtx34_Scale(mtx, &scale);
                Model_DrawMtx(self->models[i], layer, mtx, NULL);
                Mtx34_dtor(mtx, -1);
            }
        }
    }
    for (s32 i = 0; i < 3; i++) {
        s32 color = -1;

        if (i < 3 && !self->slotUsed[i]) {
            /* Buttons that cannot be used are dark grey. */
            color = 0x323232FF;
        }
        /* Alignment 0 = left, 2 = centred around the text position. */
        if (self->textAlign[i] == 0) {
            FontMgr_Print(gFontMgr, 1, self->textPos[i].x, self->textPos[i].z, self->textSize[i].x, color, self->fontSize[i],
                          self->texts[i]);
        } else if (self->textAlign[i] == 2) {
            f32 left = self->textPos[i].x - self->textSize[i].x / 2.0f;

            FontMgr_PrintAligned(gFontMgr, 0, left, self->textPos[i].z, left + self->textSize[i].x, self->textSize[i].x, color,
                                 self->fontSize[i], self->texts[i]);
        }
    }
    CButtonGuide_Draw(self->buttonGuide);
}
}
#pragma cplusplus reset
