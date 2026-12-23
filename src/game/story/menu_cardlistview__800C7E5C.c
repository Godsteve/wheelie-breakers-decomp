/* game/story/menu_cardlistview__800C7E5C.c: CardListView_Release. Belongs to game/story/menu_cardlistview.c, kept apart because its declarations differ from its neighbours'. */
/* 800C7E5C size 0x25C tested: deletes models of the 4 blocks and 126 card icons each | live: off: panel not taken apart when the shop is left */
#include "wb/story.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern "C" {
typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;
typedef struct CTextPaneSet CTextPaneSet;
typedef struct CCardThumb CCardThumb;
typedef struct CNewMark CNewMark;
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
void *Model_dtor(void *self, s32 flag);
void *Anm_dtor(void *self, s32 flag);
void *AnmBlend_dtor(void *self, s32 flag);
void *G3dResource_dtor(void *self, s32 flag);
void *CCardThumb_dtor(CCardThumb *self, s32 flag);
void *CNewMark_dtor(CNewMark *self, s32 flag);
void *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag);
void __dl__FPv(void *ptr);

static inline CardListSlot *CardListPanel_GetSlot(CardListPanel *self, s32 slot) { return &self->slots[slot]; }
static inline void CardListSlot_Release(CardListSlot *slot) {

    for (s32 j = 0; j < 2; j++) {
        if (slot->anims[j] != NULL) {
            Anm_dtor(slot->anims[j], 1);
            slot->anims[j] = NULL;
        }
    }
    if (slot->blend != NULL) {
        AnmBlend_dtor(slot->blend, 1);
        slot->blend = NULL;
    }
    for (s32 j = 0; j < CARD_COUNT; j++) {
        if (slot->thumbs[j] != NULL) {
            CCardThumb_dtor(slot->thumbs[j], 1);
            slot->thumbs[j] = NULL;
        }
    }
    slot->thumb = NULL;
    if (slot->model2 != NULL) {
        Model_dtor(slot->model2, 1);
        slot->model2 = NULL;
    }
    if (slot->newMark != NULL) {
        CNewMark_dtor(slot->newMark, 1);
        slot->newMark = NULL;
    }
    if (slot->model3 != NULL) {
        Model_dtor(slot->model3, 1);
        slot->model3 = NULL;
    }
}

/* Frees everything the card list owns: animations of header, scroll bar and cursor, the four slots, all models,
 * the text places and the layout file. */
void CardListView_Release(CardListPanel *self) {

    if (self->headerAnims[0] != NULL) {
        Anm_dtor(self->headerAnims[0], 1);
        self->headerAnims[0] = NULL;
    }
    if (self->headerAnims[1] != NULL) {
        Anm_dtor(self->headerAnims[1], 1);
        self->headerAnims[1] = NULL;
    }
    if (self->scrollAnim != NULL) {
        Anm_dtor(self->scrollAnim, 1);
        self->scrollAnim = NULL;
    }
    /* The four visible card slots. */
    for (s32 i = 0; i < 4; i++) {
        CardListSlot_Release(CardListPanel_GetSlot(self, i));
    }
    for (s32 i = 0; i < 4; i++) {
        /* The four models that are drawn over a locked slot. */
        CardListPart *tab = &self->tabs[i];

        if (tab->model != NULL) {
            Model_dtor(tab->model, 1);
            tab->model = NULL;
        }
    }
    CardListPart *part;
    /* Header, scroll bar, the four slots and the cursor. */
    for (s32 i = 0; i < 7; i++) {
        part = self->parts2[i];

        if (part->model != NULL) {
            Model_dtor(part->model, 1);
            part->model = NULL;
        }
        if (part->panes != NULL) {
            CTextPaneSet_dtor(part->panes, 1);
            part->panes = NULL;
        }
    }
    for (s32 i = 0; i < self->cursorAnimCount; i++) {
        if (self->cursorAnims[i] != NULL) {
            Anm_dtor(self->cursorAnims[i], 1);
            self->cursorAnims[i] = NULL;
        }
    }
    /* The list of the cursor animations itself. */
    if (self->cursorAnims != NULL) {
        __dl__FPv(self->cursorAnims);
        self->cursorAnims = NULL;
    }
    if (self->res != NULL) {
        G3dResource_dtor(self->res, 1);
        self->res = NULL;
    }
}
}
#pragma cplusplus reset
