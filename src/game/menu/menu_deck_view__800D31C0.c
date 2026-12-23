/* game/menu/menu_deck_view__800D31C0.c: CDeckView_SetDeck. Belongs to game/menu/menu_deck_view.c, kept apart because its declarations differ from its neighbours'. */
/* 800D31C0 size 0x314 tested: rebuilds 25 thumbs from s16 card list | live: called with 1 and 3 cards: those shown; off: no cards */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
    u8 isShort;                 /* 0x33C1 more cards in the deck than owned */
    s16 destinyCard;            /* 0x33C2 */
    VEC3 scale;                 /* 0x33C4 */
    void *res;                  /* 0x33D0 */
    CButtonGuide *buttonGuide;          /* 0x33D4 */
    CButtonGuide *buttonGuide2;         /* 0x33D8 */
    CNewMark *newMarks[6];      /* 0x33DC */
} DeckView;
void *operator_new(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
CCardThumb *CCardThumb_ctor(CCardThumb *self);
void *CCardThumb_dtor(CCardThumb *self, s32 flag);
void CCardThumb_SetCard(CCardThumb *self, u8 card);
void CCardThumb_SetSize(CCardThumb *self, u32 size);
void CCardThumb_SetPos(CCardThumb *self, const VEC3 *pos);

static inline void CDeckView_ClearCards(DeckView *self) {
    DeckCard *card = self->cards;

    for (s32 i = 0; i < 25; i++, card++) {
        if (card->thumb != NULL) {
            if (card->thumb != NULL) {
                CCardThumb_dtor(card->thumb, 1);
                card->thumb = NULL;
            }
        }
        card->thumb = NULL;
    }
}

/* Shows up to 25 cards. When stock is given, copies that are not owned are placed at height (y) 0 instead of on
 * their place, and isShort is set. */
void CDeckView_SetDeck(DeckView *self, s16 *cards, s32 count, const s16 *stock, s16 destinyCard) {
    DeckCard *deckCard = self->cards;
    s16 *left;
    s32 i;
    s16 needed[150];
    s16 owned[150];

    CDeckView_ClearCards(self);

    if (count > 0) {
        if (count >= 25) {
            count = 25;
        }
        self->destinyCard = destinyCard;
        memset(needed, 0, sizeof(needed));
        for (s32 i = 0; i < count; i++) {
            needed[cards[i]]++;
        }
        memset(owned, 0, sizeof(owned));
        if (stock != NULL) {
            memcpy(owned, stock, sizeof(owned));
        }
        self->isShort = 0;
        left = owned;
                for (i = 0; i < count; deckCard++, i++) {
            u8 card = cards[i];

            if (card < 126) {
                CCardThumb *thumb = (CCardThumb *)operator_new(sizeof(CCardThumb), 1);
                VEC3 pos;

                if (thumb != NULL) {
                    thumb = CCardThumb_ctor(thumb);
                }
                deckCard->thumb = thumb;
                CCardThumb_SetCard(thumb, card);
                CCardThumb_SetSize(deckCard->thumb, 0);
                memcpy(&pos, &self->panes[i + 10].pos, sizeof(pos));
                pos.y += 1.2f;
                if (stock != NULL && stock[card] < needed[card]) {
                    if (left[card] <= 0) {
                        pos.y = 0.0f;
                    }
                    left[card]--;
                    self->isShort = 1;
                }
                CCardThumb_SetPos(deckCard->thumb, &pos);
            }
        }
    }
}
}
#pragma cplusplus reset
