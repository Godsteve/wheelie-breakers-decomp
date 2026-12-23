/* game/story/menu_storyview_part2.c  0x800B89E0-0x800B8D80. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void StoryView_Update(void);

/* 800B89E0 size 0x4 likely: per-frame step called by the ctrl; class name invented | live: ran only where expected */
void StoryView_Update(void) {

}

/* 800B89E4 size 0x39C tested: draws the models, then texts, button guide; class name invented | live: off: the part of the screen that it draws is gone */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 index);
SaveSlot *GameData_GetActiveSlot(void *self);
void *CTextPaneSet_FindPane(TextPaneSet *self, const char *name);
f32 CTextPane_DrawText(void *self, const char *text, s32 wrap, u32 color);

typedef struct StoryView {
    TextPaneSet *textPanes; /* 0x000 */
    void *models[23];       /* 0x004 */
    StoryVec3 modelPos[6];  /* 0x060 */
    u8 unkA8[0xC];
    s32 cursor;             /* 0x0B4 */
    s32 ready;              /* 0x0B8 */
    StoryVec3 textPos[28];  /* 0x0BC */
    StoryVec3 textSize[28]; /* 0x20C */
    s32 fontSize[28];       /* 0x35C */
    s32 textAlign[28];      /* 0x3CC: 0 left, 2 centre */
    const char *texts[28];  /* 0x43C: 4-11 titles, 12-27 the two sets of subtitles */
    u8 unk4AC[0x20];
    void *buttonGuide;      /* 0x4CC */
    f32 wideScale;          /* 0x4D0 */
} StoryView;

typedef struct StoryText {
    s32 file;   /* text file */
    s32 group;
    s32 id;
} StoryText;
/* texts of the view, loaded by StoryView_Start: heading, ..., 4-11 titles, 12-19 and 20-27 subtitles */
const StoryText lbl_80255D38[28] = {
    {13, 0, 1248}, {13, 0, 1660}, {13, 0, 1250}, {13, 0, 1662},
    {21, 0, 3000}, {21, 0, 3001}, {21, 0, 3002}, {21, 0, 3003},
    {21, 0, 3004}, {21, 0, 3005}, {21, 0, 3006}, {21, 0, 3007},
    {22, 0, 3100}, {22, 0, 3102}, {22, 0, 3103}, {22, 0, 3104},
    {22, 0, 3105}, {22, 0, 3107}, {22, 0, 3109}, {22, 0, 3110},
    {22, 0, 3101}, {22, 0, 3102}, {22, 0, 3103}, {22, 0, 3104},
    {22, 0, 3106}, {22, 0, 3108}, {22, 0, 3109}, {22, 0, 3111},
};


static inline void StoryView_PlaceModel(StoryView *self, s32 index, Mtx34 *mtx) {
    StoryVec3 scale;

    Mtx34_SetTrans(mtx, &self->modelPos[index]);
    scale.x = self->wideScale;
    scale.y = 1.0f;
    scale.z = 1.0f;
    Mtx34_Scale(mtx, &scale);
}

/* Draws the story menu: buttons, the title and subtitle of the present chapter, the picture of the character
 * and the button guide. */
void StoryView_Draw(StoryView *self, void *layer) {
    Mtx34 mtx;
    s32 i;
    s32 text;

    Mtx34_ctor(&mtx);
    if (self->ready) {
        for (i = 0; i < 3; i++) {
            /* Two buttons and the window. */
            StoryView_PlaceModel(self, i, &mtx);
            Model_DrawMtx(self->models[i], layer, &mtx, NULL);
        }
        for (text = 0; text < 2; text++) {
            /* Alignment 0 starts at the left edge; 2 centres the text in its box. */
            if (self->textAlign[text] == 0) {
                FontMgr_Print(gFontMgr, 1, -1, self->textPos[text].x, self->textPos[text].z, self->textSize[text].x, self->fontSize[text], self->texts[text]);
            } else if (self->textAlign[text] == 2) {
                f32 left = self->textPos[text].x - self->textSize[text].x / 2.0f;

                FontMgr_PrintAligned(gFontMgr, 1, -1, left, self->textPos[text].z, left + self->textSize[text].x, self->textSize[text].x, self->fontSize[text], self->texts[text]);
            }
        }
        {
            /* The story has 12 stages in 8 chapters; some chapters have two versions, one for the first and one for the second way through the story. */
            s32 chapters[12] = {0, 0, 1, 2, 3, 4, 4, 5, 5, 6, 7, 7};
            s32 isSecondHalf[12] = {0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 1};
            static const char titlePane[] = "font_18_C_a";
            static const char subtitlePane[] = "font_18_C_b";
            static const char sparePane[] = "font_18_C_c";
            const char *paneNames[3] = {titlePane, subtitlePane, sparePane};
            /* The names are the names of the text places in the layout. Only the first two are used. */
            SaveSlot *slot = GameData_GetActiveSlot(gGameData);

            CTextPane_DrawText(CTextPaneSet_FindPane(self->textPanes, paneNames[0]), self->texts[chapters[slot->stage] + 4], 0, -1);
            /* The second version of a chapter has its own subtitle. */
            if (isSecondHalf[slot->stage] == 0) {
                CTextPane_DrawText(CTextPaneSet_FindPane(self->textPanes, paneNames[1]), self->texts[chapters[slot->stage] + 12], 1, -1);
            } else {
                CTextPane_DrawText(CTextPaneSet_FindPane(self->textPanes, paneNames[1]), self->texts[chapters[slot->stage] + 20], 1, -1);
            }
        }
        {
            /* The character, on layer 1. */
            StoryView_PlaceModel(self, 4, &mtx);
            Model_DrawMtx(self->models[20], SceneManager_GetLayer(g_sceneManager, 1), &mtx, NULL);
        }
        SceneManager_GetLayer(g_sceneManager, 18);
        /* This only works out a matrix; nothing is drawn with it. */
        for (i = 3; i < 4; i++) {
            Mtx34 frameMtx;

            Mtx34_ctor(&frameMtx);
            StoryView_PlaceModel(self, i, &frameMtx);
            Mtx34_dtor(&frameMtx, -1);
        }
        CButtonGuide_Draw(self->buttonGuide);
    }
    Mtx34_dtor(&mtx, -1);
}
#pragma pop
