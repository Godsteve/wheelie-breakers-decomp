/* game/menu/cardshop_card_list_panel__800C876C.c: CCardListPanel_DrawSlots. Belongs to game/menu/cardshop_card_list_panel.c, kept apart because its declarations differ from its neighbours'. */
/* 800C876C size 0x588 tested: prints card name, ATK/DEF, price and stock count per slot | live: off: names, ATK/DEF, counts and thumbs gone */
#include "wb/menu.h"

#pragma pool_strings on
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
#define CARD_COUNT 126

typedef struct CardListPart {
    /* 0x00 */ void *model;
    /* 0x04 */ CTextPaneSet *panes;     /* text places read from the layout */
    /* 0x08 */ VEC3 pos;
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
    /* 0x0BC */ u8 showLock;
    /* 0x0BD */ u8 isNew;
    /* 0x0BE */ u8 isSelected;
    /* 0x0C0 */ CCardThumb *thumbs[CARD_COUNT];
    /* 0x2B8 */ CCardThumb *thumb;      /* the one shown now */
    /* 0x2BC */ void *selectModel;
    /* 0x2C0 */ CNewMark *newMark;
    /* 0x2C4 */ void *destinyModel;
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
    /* 0xD10 */ CardListPart locks[4];         /* drawn over a slot */
    /* 0xD70 */ u8 unkD70[8];
    /* 0xD78 */ s32 tabCount[4];
    /* 0xD88 */ CardListPart *parts[7];
    /* 0xDA4 */ CardListPart *parts2[7];
    /* 0xDC0 */ const char *tabNames[4];
    /* 0xDD0 */ u8 unkDD0;
    /* 0xDD1 */ u8 hideDeckCount;
    /* 0xDD2 */ s16 destinyCard;
    /* 0xDD4 */ VEC3 scale;
    /* 0xDE0 */ void *res;
} CardListPanel;
typedef struct Graphics {
    u8 unk0[0x18];
    u8 isWide;                  /* 0x18 */
} Graphics;
extern Graphics *g_graphics;
typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *trans);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, VEC3 *scale);
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void SceneLayer_GetViewport(void *self, s32 *x, s32 *y, s32 *width, s32 *height);
typedef struct CardRecord {
    u16 number;
    u16 kind;                   /* 0x2: 0 monster */
    u16 index;
} CardRecord;
typedef struct MonsterRecord {
    u8 unk0[8];
    s16 attack;                 /* 0x8 */
    s16 defence;                /* 0xA */
} MonsterRecord;
extern void *gCardInfo;
static VEC3 sDestinyMarkOffset(0.0f, 3.0f, 0.0f);
static VEC3 sNewMarkOffset(0.0f, 2.0f, -10.0f);
static VEC3 sSelectOffset(0.0f, 5.0f, 0.0f);
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *dst, s32 value, u32 size);
s32 sprintf(char *dst, const char *format, ...);
CardRecord *CardInfo_GetCard(void *self, s32 card);
MonsterRecord *CardInfo_GetMonster(void *self, s32 card);
const char *CardInfo_GetCardShortName(void *self, s32 card);
CTextPane *CTextPaneSet_GetPane(CTextPaneSet *self, u32 index);
f32 CTextPane_DrawText(CTextPane *self, const char *text, s32 wrap, u32 color);
void CCardThumb_Draw(CCardThumb *self);
void CNewMark_SetPos(CNewMark *self, const VEC3 *pos);
void CNewMark_Draw(CNewMark *self);
extern const char lbl_80256B2C[]; /* 0x22 "  %d", 0x27 "%d", 0x2A "%s %s %s %s", 0x36 "ATK", 0x3A "DEF" */

/* Draws the contents of the four visible slots: name, attack and defence, the numbers of copies, the card
 * picture and the marks over it (locked, sold out, NEW, Destiny Draw card). */
void CCardListPanel_DrawSlots(CardListPanel *self) {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    SceneLayer_GetViewport(SceneManager_GetLayer(g_sceneManager, 0x12), &x, &y, &width, &height);
    s32 centre;
    void *cardInfo;
    CardListPart *part;

    part = NULL;
    cardInfo = gCardInfo;
    /* The middle of the screen, needed to narrow the places for a 16:9 picture. */
    centre = (x + width) / 2;
    void *layer = SceneManager_GetLayer(g_sceneManager, 0x12);
    char text[0x40];
    Mtx34 mtx;
    Mtx34_ctor(&mtx);
    for (s32 i = 0; i < 4; i++) {
        CardListSlot *slot = &self->slots[i];

        /* Empty slots are skipped. */
        if (slot->thumb != NULL && slot->part.visible == 1) {
            VEC3 pos;

            if (slot->name != NULL) {
                CardRecord *card;
                MonsterRecord *monster;
                CTextPane *pane;

                part = &slot->part;
                card = CardInfo_GetCard(cardInfo, slot->cardId);
                /* Text place 0: name of the card. */
                pane = CTextPaneSet_GetPane(slot->part.panes, 0);
                CTextPane_DrawText(pane, CardInfo_GetCardShortName(cardInfo, slot->cardId), 0, 0xFFFFFFFF);
                memset(text, 0, sizeof(text));
                /* Text place 1: attack and defence, only for monster cards. Numbers below 1000 get two spaces in front. */
                pane = CTextPaneSet_GetPane(slot->part.panes, 1);
                switch (card->kind) {
                case 0:
                    monster = CardInfo_GetMonster(cardInfo, slot->cardId);
                    if (monster != NULL) {
                        char attack[0x20];
                        char defence[0x20];

                        memset(attack, 0, sizeof(attack));
                        if (monster->attack < 1000) {
                            sprintf(attack, lbl_80256B2C + 0x22, monster->attack);
                        } else {
                            sprintf(attack, lbl_80256B2C + 0x27, monster->attack);
                        }
                        memset(defence, 0, sizeof(defence));
                        if (monster->defence < 1000) {
                            sprintf(defence, lbl_80256B2C + 0x22, monster->defence);
                        } else {
                            sprintf(defence, lbl_80256B2C + 0x27, monster->defence);
                        }
                        sprintf(text, lbl_80256B2C + 0x2A, lbl_80256B2C + 0x36, attack, lbl_80256B2C + 0x3A, defence);
                        CTextPane_DrawText(pane, text, 0, 0xFFFFFFFF);
                    }
                    break;
                }
                /* Text place 2: copies in the deck. It can be switched off. */
                if (self->hideDeckCount != 1) {
                    memset(text, 0, sizeof(text));
                    sprintf(text, lbl_80256B2C + 0x27, slot->deckCount);
                    CTextPane_DrawText(CTextPaneSet_GetPane(slot->part.panes, 2), text, 0, 0xFFFFFFFF);
                }
                memset(text, 0, sizeof(text));
                /* Text place 3: copies outside the deck. */
                sprintf(text, lbl_80256B2C + 0x27, slot->stockCount);
                CTextPane_DrawText(CTextPaneSet_GetPane(slot->part.panes, 3), text, 0, 0xFFFFFFFF);
            }
            CCardThumb_Draw(slot->thumb);
            /* The model of a locked row. */
            if (slot->showLock) {
                memcpy(&pos, &slot->part.pos, sizeof(pos));
                pos.y += 1.0f;
                if (g_graphics->isWide) {
                    pos.x = self->scale.x * (pos.x - centre) + centre;
                }
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                part = &self->locks[i];
                Model_DrawMtx(part->model, layer, &mtx, NULL);
            }
            /* In the shop this mark is Sold Out. */
            if (slot->isSelected) {
                memcpy(&pos, &part->panes->pos, sizeof(pos));
                pos += sSelectOffset;
                if (g_graphics->isWide) {
                    pos.x = self->scale.x * (pos.x - centre) + centre;
                }
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(slot->selectModel, layer, &mtx, NULL);
            }
            /* NEW mark next to the picture. */
            if (slot->isNew) {
                memcpy(&pos, &slot->thumb->pos, sizeof(pos));
                pos += sNewMarkOffset;
                if (g_graphics->isWide) {
                    pos.x = self->scale.x * (pos.x - centre) + centre;
                }
                CNewMark_SetPos(slot->newMark, &pos);
                CNewMark_Draw(slot->newMark);
            }
            /* The card that is set for the Destiny Draw. */
            if (self->destinyCard != -1 && self->destinyCard == slot->cardId) {
                memcpy(&pos, &slot->thumb->pos, sizeof(pos));
                pos += sDestinyMarkOffset;
                if (g_graphics->isWide) {
                    pos.x = self->scale.x * (pos.x - centre) + centre;
                }
                Mtx34_SetTrans(&mtx, &pos);
                Mtx34_Scale(&mtx, &self->scale);
                Model_DrawMtx(slot->destinyModel, layer, &mtx, NULL);
            }
        }
    }
    Mtx34_dtor(&mtx, -1);
}
}
#pragma cplusplus reset
