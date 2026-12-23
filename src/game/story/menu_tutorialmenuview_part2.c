/* game/story/menu_tutorialmenuview_part2.c  0x800C011C-0x800C02B4. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void TutorialMenuView_Update(void);

/* 800C011C size 0x4 likely: per-frame step called by the ctrl; class name invented | live: ran only where expected */
void TutorialMenuView_Update(void) {

}

/* 800C0120 size 0x194 tested: draws the models, then texts, button guide; class name invented | live: off: the part of the screen that it draws is gone */
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
extern void *gFontMgr;
f32 FontMgr_Print(void *self, s32 wrap, u32 color, f32 x, f32 y, f32 width, s32 fontKind, const char *text);
f32 FontMgr_PrintAligned(void *self, s32 wrap, u32 color, f32 left, f32 y, f32 right, f32 width, s32 fontKind, const char *text);
void CButtonGuide_Draw(void *self);
typedef struct TutorialMenuView {
    void *models[21];       /* 0x000 */
    StoryVec3 modelPos[7];  /* 0x054 */
    u8 unkA8[0x14];
    s32 cursor;             /* 0x0BC */
    s32 visible;            /* 0x0C0 */
    StoryVec3 textPos[6];   /* 0x0C4 */
    StoryVec3 textSize[6];  /* 0x10C */
    s32 fontSize[6];        /* 0x154 */
    s32 textAlign[6];       /* 0x16C: 0 left, 2 centre */
    const char *texts[6];   /* 0x184: 3-5 are the help lines */
    u8 isDone[4];           /* 0x19C: marks behind the three buttons */
    void *buttonGuide;      /* 0x1A0 */
    f32 wideScale;          /* 0x1A4 */
} TutorialMenuView;

/* Draws the tutorial menu: buttons with texts, the marks at finished tutorials and the button guide. */
void TutorialMenuView_Draw(TutorialMenuView *self, void *layer) {
    s32 i;
    s32 text;

    if (self->visible) {
        for (i = 0; i < 7; i++) {
            Mtx34 mtx;
            StoryVec3 scale;

            Mtx34_ctor(&mtx);
            /* Put the model in place and narrow it for a 16:9 picture. */
            Mtx34_SetTrans(&mtx, &self->modelPos[i]);
            scale.x = self->wideScale;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(&mtx, &scale);
            /* Model 6 only marks the place of the button guide. */
            if (i != 6) {
                if (i == 3 || i == 4 || i == 5) {
                    /* Models 3 to 5 are only shown for finished tutorials. */
                    if (self->isDone[i - 3]) {
                        Model_DrawMtx(self->models[i], layer, &mtx, NULL);
                    }
                } else {
                    Model_DrawMtx(self->models[i], layer, &mtx, NULL);
                }
            }
            Mtx34_dtor(&mtx, -1);
        }
    }
    for (text = 0; text < 3; text++) {
        /* Alignment 0 starts at the left edge; 2 centres the text in its box. */
        if (self->textAlign[text] == 0) {
            FontMgr_Print(gFontMgr, 1, -1, self->textPos[text].x, self->textPos[text].z, self->textSize[text].x, self->fontSize[text], self->texts[text]);
        } else if (self->textAlign[text] == 2) {
            f32 left = self->textPos[text].x - self->textSize[text].x / 2.0f;

            FontMgr_PrintAligned(gFontMgr, 0, -1, left, self->textPos[text].z, left + self->textSize[text].x, self->textSize[text].x, self->fontSize[text], self->texts[text]);
        }
    }
    CButtonGuide_Draw(self->buttonGuide);
}
