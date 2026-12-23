/* game/story/menu_storyselectview_part2.c  0x800BAAAC-0x800BAD18. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void StorySelectView_Update(void);

/* 800BAAAC size 0x4 likely: per-frame step called by the ctrl; class name invented | live: ran only where expected */
void StorySelectView_Update(void) {

}

/* 800BAAB0 size 0x268 tested: draws the models, then texts, button guide; class name invented | live: off: the part of the screen that it draws is gone */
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
typedef struct StageRow {
    s32 stages[4];          /* numbers of the stages in this row, 0 none */
} StageRow;
extern StageRow sStorySelectStageTable[];
extern void *gMenuData;
void MenuData_SetHelpText(void *self, const char *text);

typedef struct StorySelectView {
    void *models[24];       /* 0x000 */
    void *anims[25];        /* 0x060 */
    StoryVec3 modelPos[12]; /* 0x0C4 */
    u8 unk154[0x18];
    s32 column;             /* 0x16C */
    s32 row;                /* 0x170 */
    s32 visible;            /* 0x174 */
    StoryVec3 textPos[13];  /* 0x178 */
    StoryVec3 textSize[13]; /* 0x214 */
    s32 fontSize[13];       /* 0x2B0 */
    s32 textAlign[12];      /* 0x2E4: 0 left, 2 centre */
    const char *texts[13];  /* 0x314 */
    const char *helpText;   /* 0x348 */
    void *buttonGuide;      /* 0x34C */
    f32 wideScale;          /* 0x350 */
} StorySelectView;

/* Draws the stage selection. Only the four stages of the present row are shown; empty places and the models
 * that belong to them are left out. */
void StorySelectView_Draw(StorySelectView *self, void *layer) {
    s32 i;
    s32 text;

    if (self->visible) {
        for (i = 0; i < 12; i++) {
            Mtx34 mtx;
            StoryVec3 scale;

            Mtx34_ctor(&mtx);
            /* Put the model in place and narrow it for a 16:9 picture. */
            Mtx34_SetTrans(&mtx, &self->modelPos[i]);
            scale.x = self->wideScale;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(&mtx, &scale);
            /* The four stage buttons. */
            if (i < 4) {
                if (sStorySelectStageTable[self->row].stages[i] != 0) {
                    Model_DrawMtx(self->models[i], layer, &mtx, NULL);
                }
            /* Models 4 and 5 belong to the second place, 6 and 7 to the fourth. */
            } else if (i >= 4 && i < 6) {
                if (sStorySelectStageTable[self->row].stages[1] != 0) {
                    Model_DrawMtx(self->models[i], layer, &mtx, NULL);
                }
            } else if (i >= 6 && i < 8) {
                if (sStorySelectStageTable[self->row].stages[3] != 0) {
                    Model_DrawMtx(self->models[i], layer, &mtx, NULL);
                }
            /* Model 11 only marks the place of the button guide. */
            } else if (i != 11) {
                Model_DrawMtx(self->models[i], layer, &mtx, NULL);
            }
            Mtx34_dtor(&mtx, -1);
        }
    }
    for (text = 0; text < 4; text++) {
        if (sStorySelectStageTable[self->row].stages[text] != 0) {
            /* Alignment 0 starts at the left edge; 2 centres the text in its box. */
            if (self->textAlign[text] == 0) {
                FontMgr_Print(gFontMgr, 1, -1, self->textPos[text].x, self->textPos[text].z, self->textSize[text].x, self->fontSize[text], self->texts[sStorySelectStageTable[self->row].stages[text]]);
            } else if (self->textAlign[text] == 2) {
                f32 left = self->textPos[text].x - self->textSize[text].x / 2.0f;

                FontMgr_PrintAligned(gFontMgr, 0, -1, left, self->textPos[text].z, left + self->textSize[text].x, self->textSize[text].x, self->fontSize[text], self->texts[sStorySelectStageTable[self->row].stages[text]]);
            }
        }
    }
    MenuData_SetHelpText(gMenuData, self->helpText);
    CButtonGuide_Draw(self->buttonGuide);
}
