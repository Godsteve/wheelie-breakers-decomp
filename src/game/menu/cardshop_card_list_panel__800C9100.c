/* game/menu/cardshop_card_list_panel__800C9100.c: CCardListPanel_SetSlotPane. Belongs to game/menu/cardshop_card_list_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 800C9100 size 0x19C tested: per-slot (a1<4) text panes from node | live: off: slot positions 0,0,0, rows drawn in the corner */
#include "wb/menu.h"

#pragma cplusplus on
extern "C" {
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

/* the panel seen from one slot: a pointer moved by the slot size */
typedef struct CardListSlotView {
    /* 0x000 */ u8 unk0[0x1F0];
    /* 0x1F0 */ CardListSlot slot;
} CardListSlotView;
#define SLOT_VIEW(self, slotNo) ((CardListSlotView *)((u8 *)(self) + (slotNo) * sizeof(CardListSlot)))
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

typedef struct GraphicsSystem {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ u8 widescreen;
} GraphicsSystem;

extern GraphicsSystem *g_graphics;
extern void *g_sceneManager;

void *memcpy(void *dst, const void *src, u32 size);
void *SceneManager_GetLayer(void *sceneManager, s32 layer);
void Mtx34_ctor(Mtx34 *mtx);
void dtor_8001DA74(Mtx34 *mtx, s32 flag);
void Mtx34_SetTrans(Mtx34 *mtx, Vec3f *trans);
void Mtx34_Scale(Mtx34 *mtx, Vec3f *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);

void SceneLayer_GetViewport(void *layer, s32 *x, s32 *y, s32 *width, s32 *height);
void CTextPaneSet_CreateFromNode(CTextPaneSet *self, void **node);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, s32 index);
void CCardThumb_SetPos(CCardThumb *self, const Vec3f *pos);

/* Places one of the four slots of the card list from a node of the layout. thumbPos is the place for the card
 * pictures and can be NULL. */
void CCardListPanel_SetSlotPane(CardListPanel *self, u8 slotNo, const Vec3f *thumbPos, void **node) {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 center;
    CardListSlotView *view;
    CTextPane *pane;

    if (slotNo < 4) {
        view = SLOT_VIEW(self, slotNo);
        CTextPaneSet_CreateFromNode(view->slot.part.panes, node);
        SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
        /* Pull the text places towards the middle of the screen by the horizontal scale. */
        center = (x + width) / 2;
        for (u32 i = 0; i < view->slot.part.panes->count; i++) {
            CTextPaneSet_GetPane(view->slot.part.panes, i)->pos.x =
                self->scale.x * (CTextPaneSet_GetPane(view->slot.part.panes, i)->pos.x - center) + center;
        }
        memcpy(&view->slot.part.pos, &view->slot.part.panes->pos, sizeof(Vec3f));
        if (thumbPos != NULL) {
            /* Every slot has a picture of each card; all get the same place. */
            CCardThumb **thumbs = view->slot.thumbs;
            for (s32 i = 0; i < CARD_COUNT; i++) {
                CCardThumb_SetPos(thumbs[i], thumbPos);
            }
        }
        /* The two numbers (copies in the deck and outside of it) are moved down a little. */
        pane = CTextPaneSet_GetPane(view->slot.part.panes, 2);
        if (pane != NULL) {
            pane->pos.z += 5.0f;
        }
        pane = CTextPaneSet_GetPane(view->slot.part.panes, 3);
        if (pane != NULL) {
            pane->pos.z += 5.0f;
        }
    }
}
}
#pragma cplusplus reset
