/* game/story/menu_storyinterview__800BD9C8.c: StoryInterView_Draw. Belongs to game/story/menu_storyinterview.c, kept apart because its declarations differ from its neighbours'. */
/* 800BD9C8 size 0x360 tested: draws the models, then texts, button guide; class name invented | live: off: the part of the screen that it draws is gone */
#include "wb/story.h"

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
typedef struct SaveSlot {
    u8 unk0[0x98A];
    s16 stage;              /* 0x98A */
} SaveSlot;
typedef struct TextPaneSet {
    StoryVec3 pos;
    void *panes;
    s32 count;
} TextPaneSet;
extern void *gGameData;
extern s32 lbl_8026D1E0[];  /* number of the map picture, per stage */
extern s32 lbl_8026D210[];  /* number of the place name, per stage */
SaveSlot *GameData_GetActiveSlot(void *self);
void *CTextPaneSet_FindPane(TextPaneSet *self, const char *name);
f32 CTextPane_DrawText(void *self, const char *text, s32 wrap, u32 color);

typedef struct StoryInterView {
    TextPaneSet *textPanes; /* 0x000 */
    void *models[13];       /* 0x004 */
    void *dummyModels[13];  /* 0x038 */
    void *anims[6];         /* 0x06C */
    void *resource;         /* 0x084 */
    StoryVec3 modelPos[13]; /* 0x088 */
    u8 unk124[8];
    s32 buttonState[3];     /* 0x12C */
    s32 cursor;             /* 0x138 */
    s32 ready;              /* 0x13C */
    StoryVec3 textPos[6];   /* 0x140 */
    StoryVec3 textSize[6];  /* 0x188 */
    s32 fontSize[6];        /* 0x1D0 */
    s32 textAlign[6];       /* 0x1E8 */
    const char *texts[6];   /* 0x200 */
    void *buttonGuide;      /* 0x218 */
    f32 wideScale;          /* 0x21C */
    const char *titles[8];      /* 0x220 */
    const char *subtitles[16];  /* 0x240: first and second set of eight */
    const char *placeNames[11]; /* 0x280 */
} StoryInterView;

typedef struct PaneName1 {
    const char *names[1];
} PaneName1;
typedef struct PaneName2 {
    const char *names[2];
} PaneName2;
extern PaneName1 lbl_803B3B38; /* "font_18_C_a1" */
extern const PaneName2 lbl_803B3B40; /* "font_18_L_a", "font_18_L_b" */

/* Draws the intermission menu: buttons, picture and name of the place of the next race, title and subtitle of
 * the chapter, and the button guide. */
void StoryInterView_Draw(StoryInterView *self, void *layer) {
    SaveSlot *slot = GameData_GetActiveSlot(gGameData);
    s32 i;
    s32 text;

    if (self->ready) {
        for (i = 0; i < 6; i++) {
            Mtx34 mtx;
            StoryVec3 scale;

            Mtx34_ctor(&mtx);
            /* Put the model in place and narrow it for a 16:9 picture. */
            Mtx34_SetTrans(&mtx, &self->modelPos[i]);
            scale.x = self->wideScale;
            scale.y = 1.0f;
            scale.z = 1.0f;
            Mtx34_Scale(&mtx, &scale);
            /* The sixth model is chosen by the stage: a picture of the place, with its name. */
            if (i == 5) {
                PaneName1 pane = lbl_803B3B38;

                Model_DrawMtx(self->models[i + lbl_8026D1E0[slot->stage]], layer, &mtx, NULL);
                CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[1], pane.names[0]), self->placeNames[lbl_8026D210[slot->stage]], 0, -1);
            } else {
                Model_DrawMtx(self->models[i], layer, &mtx, NULL);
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
    {
        /* The story has 12 stages in 8 chapters; some chapters have two versions, one for the first and one for the second way through the story. */
        s32 chapters[12] = {0, 0, 1, 2, 3, 4, 4, 5, 5, 6, 7, 7};
        s32 isSecondHalf[12] = {0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1};
        PaneName2 pane = lbl_803B3B40;

        CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[0], pane.names[0]), self->titles[chapters[slot->stage]], 0, -1);
        /* The second version of a chapter has its own subtitle. */
        if (isSecondHalf[slot->stage] == 0) {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[0], pane.names[1]), self->titles[chapters[slot->stage] + 8], 0, -1);
        } else {
            CTextPane_DrawText(CTextPaneSet_FindPane(&self->textPanes[0], pane.names[1]), self->titles[chapters[slot->stage] + 16], 0, -1);
        }
    }
    CButtonGuide_Draw(self->buttonGuide);
}
