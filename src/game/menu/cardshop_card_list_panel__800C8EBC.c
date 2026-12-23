/* game/menu/cardshop_card_list_panel__800C8EBC.c: CCardListPanel_SetHeaderPane. Belongs to game/menu/cardshop_card_list_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 800C8EBC size 0x124 tested: reads text pane from node, widescreen x scale | live: off: header position 0,0,0, tab header drawn in the screen corner */
#include "wb/menu.h"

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

/* Places the header of the card list. The node of the layout gives the place and the text places below it;
 * these are then pulled towards the middle of the screen by the horizontal scale. */
void CCardListPanel_SetHeaderPane(CardListPanel *self, s32 unused, void **node) {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 center;
    u32 i;

    CTextPaneSet_CreateFromNode(self->header.panes, node);
    memcpy(&self->header.pos, &self->header.panes->pos, sizeof(Vec3f));
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    /* The middle of the screen. */
    center = (x + width) / 2;
    for (i = 0; i < self->header.panes->count; i++) {
        CTextPaneSet_GetPane(self->header.panes, i)->pos.x =
            self->scale.x * (CTextPaneSet_GetPane(self->header.panes, i)->pos.x - center) + center;
    }
}
