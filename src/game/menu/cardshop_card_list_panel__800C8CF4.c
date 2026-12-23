/* game/menu/cardshop_card_list_panel__800C8CF4.c: CCardListPanel_Draw. Belongs to game/menu/cardshop_card_list_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 800C8CF4 size 0x1C8 tested: draws 7 parts, calls DrawSlots, prints tab label with count "%s(%d)" | live: off: list gone */
#include "wb/menu.h"

#pragma pool_strings on
typedef struct CTextPaneSet CTextPaneSet;
#define CARD_COUNT 126

typedef struct CardListPart {
    /* 0x00 */ void *model;
    /* 0x04 */ CTextPaneSet *panes;     /* text places read from the layout */
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ u8 visible;
} CardListPart; /* size 0x18 */

typedef struct CardListSlot {
    /* 0x000 */ CardListPart part;
    /* 0x018 */ void *anims[2];         /* card kind: frame colour and icon */
    /* 0x020 */ void *blend;
    /* 0x024 */ const char *name;
    /* 0x028 */ s32 unk28[2];
    /* 0x030 */ s32 deckCount;
    /* 0x034 */ s32 stockCount;
    /* 0x038 */ s32 cardId;
    /* 0x03C */ u8 unk3C[0x80];
    /* 0x0BC */ u8 flags[3];
    /* 0x0C0 */ CCardThumb *thumbs[CARD_COUNT];
    /* 0x2B8 */ CCardThumb *thumb;      /* the one shown now */
    /* 0x2BC */ void *model2;
    /* 0x2C0 */ CNewMark *newMark;
    /* 0x2C4 */ void *model3;
} CardListSlot; /* size 0x2C8 */

typedef struct CardListPanel {
    /* 0x000 */ CardListPart header;
    /* 0x018 */ void *headerAnims[2];
    /* 0x020 */ u8 tab;
    /* 0x024 */ u8 unk24[0x190];
    /* 0x1B4 */ CardListPart scrollBar;
    /* 0x1CC */ void *scrollAnim;
    /* 0x1D0 */ CardListPart cursor;
    /* 0x1E8 */ void **cursorAnims;
    /* 0x1EC */ s32 cursorAnimCount;
    /* 0x1F0 */ CardListSlot slots[4];
    /* 0xD10 */ CardListPart tabs[4];
    /* 0xD70 */ u8 unkD70[8];
    /* 0xD78 */ s32 tabCount[4];
    /* 0xD88 */ CardListPart *parts[7];
    /* 0xDA4 */ CardListPart *parts2[7];
    /* 0xDC0 */ const char *tabNames[4];
    /* 0xDD0 */ u8 unkDD0;
    /* 0xDD4 */ Vec3f scale;
    /* 0xDE0 */ void *res;
} CardListPanel;
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, const void *trans);
void Mtx34_Scale(Mtx34 *mtx, const void *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;
extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 index);
void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);
void CCardListPanel_DrawSlots(CardListPanel *self);
void *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
f32 CTextPane_DrawText(void *self, const char *text, s32 wrap, u32 color);
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, int value, u32 size);
int sprintf(char *dst, const char *format, ...);

typedef struct CardListPanelText {
    char unk0[0x3E];
    char tabFormat[10]; /* "%s" and the number in full-width brackets */
} CardListPanelText;
extern const CardListPanelText lbl_80256B2C;

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

static inline void CardListPanel_DrawTabName(CardListPanel *self) {
    char text[32];
    u8 tab = self->tab;
    void *pane = CTextPaneSet_GetPane(self->header.panes, tab);
    const char *name = self->tabNames[tab];

    memset(text, 0, sizeof(text));
    sprintf(text, lbl_80256B2C.tabFormat, name, self->tabCount[tab]);
    CTextPane_DrawText(pane, text, 0, -1);
}

/* Draws the whole card list: the seven parts (header, scroll bar, slots and cursor), then the contents of the
 * slots and the name of the category. */
void CCardListPanel_Draw(CardListPanel *self) {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 center;
    void *layer;
    CardListPart *part;
    s32 i;

    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 18), &x, &y, &width, &height);
    /* The middle of the screen. */
    center = (x + width) / 2;
    layer = SceneManager_GetLayer(g_sceneManager, 18);
    {
        Mtx34 mtx;
        Vec3f pos;

        Mtx34_ctor(&mtx);
        for (i = 0; i < 7; i++) {
            part = self->parts[i];
            if (part != NULL && part->visible == 1) {
                memcpy(&pos, &part->pos, sizeof(pos));
                /* Pull the place towards the middle for a 16:9 picture. */
                if (g_graphics->widescreen) {
                    pos.x = self->scale.x * (pos.x - center) + center;
                }
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(part->model, layer, &mtx, NULL);
            }
        }
        CCardListPanel_DrawSlots(self);
        CardListPanel_DrawTabName(self);
        Mtx34_dtor(&mtx, -1);
    }
}
