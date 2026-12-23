/* game/menu/cardshop_card_list_panel__800C9320.c: CCardListPanel_SetSlotCard. Belongs to game/menu/cardshop_card_list_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 800C9320 size 0x178 tested: sets card id, name, attribute frame, counts and flags of slot | live: called with card 5, 7/8: row shows Red Dragon Archfiend 7/8; off: rows empty */
#include "wb/menu.h"

#pragma use_lmw_stmw off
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
typedef struct CardRecord {
    u16 number;
    u16 kind;       /* 0 monster, 1 magic, 2 trap */
    u16 index;
} CardRecord;
typedef struct MonsterRecord {
    u8 unk0[4];
    s16 level;
} MonsterRecord;
extern void *gCardInfo;
const char *CardInfo_GetCardDetailName(void *self, s32 cardId);
CardRecord *CardInfo_GetCard(void *self, s32 cardId);
MonsterRecord *CardInfo_GetMonster(void *self, s32 cardId);
void Anm_SetFrame(void *anm, f32 frame);

/* Shows a card in one of the four slots. deckCount and stockCount are the copies in the deck and outside of it.
 * flag0 marks a locked row, flag2 puts the Sold Out mark over it; flag1 switches the NEW mark on. */
void CCardListPanel_SetSlotCard(CardListPanel *self, u8 slotNo, s32 cardId, s32 deckCount, s32 stockCount, s32 flag0, s32 flag1, s32 flag2) {
    void *cardInfo;
    CCardThumb **thumbs;
    CardListSlotView *view;
    MonsterRecord *monster;
    CardRecord *card;
    s32 kind;

    if (slotNo < 4) {
        cardInfo = gCardInfo;
        view = SLOT_VIEW(self, slotNo);
        thumbs = view->slot.thumbs;
        /* The slot has a picture of every card; the card id chooses one. */
        thumbs += cardId;
        view->slot.thumb = *thumbs;
        view->slot.name = CardInfo_GetCardDetailName(cardInfo, cardId);
        card = CardInfo_GetCard(cardInfo, cardId);
        /* Frame of the slot animations: 0 effect monster, 1 magic, 2 trap, 3 normal monster, 4 synchro, 5 tuner. */
        kind = 0;
        switch (card->kind) {
        case 0:
            kind = 0;
            monster = CardInfo_GetMonster(cardInfo, cardId);
            if (monster != NULL) {
                /* The kind of the monster (+4 of its record, named level here) chooses the frame. */
                s32 levelFrames[5] = {3, 0, 0, 4, 5};

                kind = levelFrames[monster->level];
            }
            break;
        case 1:
            kind = 1;
            break;
        case 2:
            kind = 2;
            break;
        }
        Anm_SetFrame(view->slot.anims[0], kind);
        Anm_SetFrame(view->slot.anims[1], kind);
        view->slot.deckCount = deckCount;
        view->slot.stockCount = stockCount;
        view->slot.cardId = cardId;
        view->slot.part.visible = 1;
        view->slot.flags[0] = flag0;
        view->slot.flags[1] = flag1;
        view->slot.flags[2] = flag2;
    }
}
