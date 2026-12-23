/* game/menu/menu_deck_view__800D2E20.c: CDeckView_DrawButtonText. Belongs to game/menu/menu_deck_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D2E20 size 0x1BC tested: text of one of 6 rows plus new-mark | live: off: recipe name and NEW mark gone */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct DeckCard {
    u8 unk0[0x1FC];
    CCardThumb *thumb;          /* 0x1FC */
} DeckCard; /* size 0x200 */
typedef struct DeckPart {
    void *model;                /* 0x00 */
    Vec3f pos;                  /* 0x04 */
} DeckPart; /* size 0x10 */
typedef struct DeckButton {
    void *model;                /* 0x00 */
    Vec3f pos;                  /* 0x04 */
    void *anims[6];             /* 0x10 */
} DeckButton; /* size 0x28 */
typedef struct DeckView {
    void *menuData;             /* 0x0000 */
    DeckCard cards[25];         /* 0x0004 */
    DeckButton buttons[6];      /* 0x3204 */
    DeckPart parts[3];          /* 0x32F4 */
    void *cursorModel;          /* 0x3324 */
    Vec3f cursorPos;            /* 0x3328 */
    void *cursorAnim;           /* 0x3334 */
    void *setModel;             /* 0x3338 */
    void *setAnim;              /* 0x333C */
    void *kindModels[25];       /* 0x3340 */
    CTextPaneSet *panes;        /* 0x33A4 */
    CTextPaneSet *buttonPanes;  /* 0x33A8 */
    s32 unk33AC;
    s32 unk33B0;
    void *detailPanel;          /* 0x33B4 */
    u8 unk33B8;
    u8 mode;                    /* 0x33B9 */
    u8 unk33BA;
    u8 selectedButton;          /* 0x33BB */
    void *recipe;               /* 0x33BC */
    u8 unk33C0;
    s16 destinyCard;            /* 0x33C2 */
    Vec3f scale;                /* 0x33C4 */
    void *res;                  /* 0x33D0 */
    void *buttonGuide;          /* 0x33D4 */
    void *buttonGuide2;         /* 0x33D8 */
    CNewMark *newMarks[6];      /* 0x33DC */
} DeckView;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
extern Graphics *g_graphics;
extern void *g_sceneManager;
extern const VEC3 lbl_802A6CA4; /* offset of the new mark from its text pane */
void *memcpy(void *dst, const void *src, u32 size);
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
void CNewMark_SetPos(CNewMark *self, const VEC3 *pos);
void CNewMark_Draw(CNewMark *self);
CTextPane *CTextPaneSet_FindPane(CTextPaneSet *self, const char *name);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);

/* Draws the label of one of the six buttons, with the new mark next to it when isNew is set. */
void CDeckView_DrawButtonText(DeckView *self, u8 button, const char *text, s32 isNew) {
    if (self->unk33B8 != 1 && button < 6 && text != NULL) {
        if (isNew != 0 && self->newMarks[(u8)button] != NULL) {
            s32 x;
            s32 y;
            s32 width;
            s32 height;
            VEC3 pos;
            s32 centre;

            SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
            centre = (x + width) / 2;
            memcpy(&pos, &self->panes[button + 4].pos, sizeof(pos));
            pos += lbl_802A6CA4;
            if (g_graphics->isWide) {
                pos.x = self->scale.x * (pos.x - centre) + centre;
            }
            CNewMark_SetPos(self->newMarks[(u8)button], &pos);
            CNewMark_Draw(self->newMarks[(u8)button]);
        }
        {
            const char *paneNames[6] = {
                "font_18_C_a", "font_18_C_a_1", "font_18_C_a_2", "font_18_C_a_3", "font_18_C_a_4", "font_18_C_a_5",
            };
            CTextPane *pane = CTextPaneSet_FindPane(&self->panes[button + 4], paneNames[(u8)button]);

            if (pane != NULL) {
                CTextPane_DrawText(pane, text, 0, 0xFFFFFFFF);
            }
        }
    }
}
}
#pragma cplusplus reset
