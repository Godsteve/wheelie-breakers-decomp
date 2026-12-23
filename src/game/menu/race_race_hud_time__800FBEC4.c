/* game/menu/race_race_hud_time__800FBEC4.c: RaceTimeHud_Draw. Belongs to game/menu/race_race_hud_time.c, kept apart because its declarations differ from its neighbours'. */
/* 800FBEC4 size 0xA1C proven: model, lap, total and fastest texts */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/nw4r_vec3.h"
extern "C" {

typedef struct TextPane {
    VEC3 pos;
    VEC3 scale;                 /* 0x0C */
    s32 align;                  /* 0x18 0 left, 1 right, 2 centre */
    s32 fontSize;               /* 0x1C */
    char name[0x40];            /* 0x20 */
    s32 nameLength;             /* 0x60 */
} TextPane;

typedef struct TextPaneSet {
    VEC3 pos;
    TextPane *panes;            /* 0x0C */
    u32 count;                  /* 0x10 */
} TextPaneSet;

/* the lap, total and fastest times */
typedef struct RaceTimeHud {
    void *modelFile;            /* 0x00 own copy */
    void *resource;             /* 0x04 */
    void *model;                /* 0x08 */
    void *anms[2];              /* 0x0C */
    s32 isLoaded;               /* 0x14 */
    s32 isVisible;              /* 0x18 */
    s32 fadeState;              /* 0x1C */
    u32 lapColor[3];            /* 0x20 */
    u32 totalColor;             /* 0x2C */
    f32 center;                 /* 0x30 */
    f32 fadeFrame;              /* 0x34 */
    u32 fadeColor;              /* 0x38 */
    char lapText[3][0x20];      /* 0x3C */
    char totalText[0x20];       /* 0x9C */
    char fastestLapText[0x20];  /* 0xBC */
    char fastestTotalText[0x20]; /* 0xDC */
    const char *texts[9];       /* 0xFC; 5 to 7 are the labels of the laps */
    VEC3 scale;                /* 0x120 */
    TextPaneSet *panes;        /* 0x12C */
} RaceTimeHud;

typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
extern void *g_sceneManager;
extern void *gFontMgr;
void *SceneManager_GetLayer(void *self, s32 layer);
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 mode);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *pos);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Model_DrawMtx(void *self, void *layer, Mtx34 *mtx, const VEC3 *scale);
TextPane *CTextPaneSet_GetPane(TextPaneSet *self, u32 index);
f32 CTextPane_DrawText(TextPane *self, const char *text, s32 wrap, u32 color);
f32 FontMgr_GetLineHeight(void *self, s32 lines, s32 fontSize);

/* Draws the lap time display: background, the three lap times, the total time, the fastest lap and total, and
 * the note about a new record. Does nothing while the display is not loaded or hidden. */
void RaceTimeHud_Draw(RaceTimeHud *self) {
    if (self->isLoaded && self->isVisible) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 18);
        void *fontMgr = gFontMgr;
        TextPane pane;
        Mtx34 mtx;

        Mtx34_ctor(&mtx);
        /* background */
        Mtx34_SetTrans(&mtx, &self->panes->pos);
        Mtx34_Scale(&mtx, &self->scale);
        Model_DrawMtx(self->model, layer, &mtx, NULL);

        /* pane 0: title and three lap times, each one line lower */
        pane = *CTextPaneSet_GetPane(self->panes, 0);
        CTextPane_DrawText(&pane, self->texts[0], 0, 0xFFFFFFFF);
        for (s32 i = 0; i < 3; i++) {
            pane.pos.z += FontMgr_GetLineHeight(fontMgr, 1, pane.fontSize);
            CTextPane_DrawText(&pane, self->lapText[i], 0, self->lapColor[i]);
        }

        /* pane 1: title and total time */
        pane = *CTextPaneSet_GetPane(self->panes, 1);
        CTextPane_DrawText(&pane, self->texts[1], 0, 0xFFFFFFFF);
        pane.pos.z += FontMgr_GetLineHeight(fontMgr, 1, pane.fontSize);
        CTextPane_DrawText(&pane, self->totalText, 0, self->totalColor);

        /* pane 2: title, then fastest lap and fastest total with their labels */
        pane = *CTextPaneSet_GetPane(self->panes, 2);
        CTextPane_DrawText(&pane, self->texts[2], 0, 0xFFFFFFFF);
        pane.pos.z += FontMgr_GetLineHeight(fontMgr, 1, pane.fontSize);
        /* remember this line for the note below */
        TextPane notePane = pane;
        CTextPane_DrawText(&pane, self->texts[3], 0, 0xFFFFFFFF);
        pane.pos.z += FontMgr_GetLineHeight(fontMgr, 1, pane.fontSize);
        CTextPane_DrawText(&pane, self->fastestLapText, 0, 0xFFFFFFFF);
        pane.pos.z += FontMgr_GetLineHeight(fontMgr, 1, pane.fontSize);
        CTextPane_DrawText(&pane, self->texts[4], 0, 0xFFFFFFFF);
        pane.pos.z += FontMgr_GetLineHeight(fontMgr, 1, pane.fontSize);
        CTextPane_DrawText(&pane, self->fastestTotalText, 0, 0xFFFFFFFF);

        /* the note about a new record */
        if (self->fadeState != 0) {
            notePane.pos.x = self->center;
            notePane.align = 2;
            CTextPane_DrawText(&notePane, self->texts[8], 0, self->fadeColor);
        }
        Mtx34_dtor(&mtx, -1);
    }
}
}
#pragma cplusplus reset
