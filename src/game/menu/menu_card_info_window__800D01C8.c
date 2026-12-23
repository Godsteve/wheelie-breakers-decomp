/* game/menu/menu_card_info_window__800D01C8.c: CCardInfoWindow_Open. Belongs to game/menu/menu_card_info_window.c, kept apart because its declarations differ from its neighbours'. */
/* 800D01C8 size 0x2BC tested: stores {card id,type,id} descriptor, picks thumb, sets attribute frames | live: off: old card stays when details of another card are opened */
#include "wb/menu.h"

#define CARD_COUNT 126

typedef struct CardRecord {
    /* 0x0 */ u16 number;
    /* 0x2 */ u16 kind;     /* 0 monster, 1 magic, 2 trap */
    /* 0x4 */ u16 index;
} CardRecord;

typedef struct CardSet {
    /* 0x0000 */ void *cardInfo;
    /* 0x0004 */ CCardSetEntry entries[CARD_COUNT];
    /* 0x05EC */ CCardSetEntry backup[CARD_COUNT];
    /* 0x0BD4 */ s32 unkBD4;
    /* 0x0BD8 */ s32 deckMax;
    /* 0x0BDC */ s32 unkBDC;
    /* 0x0BE0 */ s32 deckCount;
    /* 0x0BE4 */ s32 stockCount;
    /* 0x0BE8 */ s32 backupCounts[3];
    /* 0x0BF4 */ s32 stockList[CARD_COUNT];
    /* 0x0DEC */ s32 deckList[1024];
    /* 0x1DEC */ s32 backupStockList[CARD_COUNT];
    /* 0x1FE4 */ s32 backupDeckList[1024];
    /* 0x2FE4 */ s32 viewIds[CARD_COUNT];
    /* 0x31DC */ s32 viewIndex[CARD_COUNT];     /* place in the source list */
    /* 0x33D4 */ s32 viewCount;
    /* 0x33D8 */ s32 *shownIds;
    /* 0x33DC */ s32 *shownCountA;
    /* 0x33E0 */ s32 *shownCountB;
    /* 0x33E4 */ s32 categoryCount[4];
    /* 0x33F4 */ u8 source;                     /* 0 deck, 1 stock */
    /* 0x33F5 */ u8 filter;
} CardSet; /* size 0x33F8 */

CardRecord *CardInfo_GetCard(void *self, s32 cardId);
void *memset(void *dst, s32 value, u32 size);
typedef struct WindowModel {
    void *model;
    u8 unk4[0x10];
} WindowModel; /* size 0x14 */
typedef struct WindowPart {
    void *model;                /* 0x00 */
    u8 unk4[0x10];
    void **anims;               /* 0x14 */
    s32 animCount;              /* 0x18 */
} WindowPart; /* size 0x1C */
typedef struct InfoWindow {
    WindowModel models[2];      /* 0x000 */
    void *monsterModel;         /* 0x028 */
    Vec3f monsterPos;           /* 0x02C */
    u8 isMonster;               /* 0x038 */
    CCardThumb *thumbs[126];    /* 0x03C one picture per card */
    CCardThumb *thumb;          /* 0x234 */
    CardRecord *card;           /* 0x238 */
    s32 ownedCount;             /* 0x23C */
    u8 unk240[5];
    u8 isLoaded;                /* 0x245 */
    CTextPaneSet *panes;        /* 0x248 */
    WindowPart parts[3];        /* 0x24C attribute, type and level of a monster; the last is also the kind of a magic or trap */
    u8 unk2A0[0x2C];
    u8 isNew;                   /* 0x2CC */
} InfoWindow;
typedef struct MonsterInfo {
    u8 unk0[0x12];
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
} MonsterInfo;
typedef struct MagicInfo {
    u8 unk0[4];
    s16 kind;                   /* 0x4 */
} MagicInfo;
typedef struct TrapInfo {
    u8 unk0[2];
    s16 kind;                   /* 0x2 */
} TrapInfo;
extern void *gCardInfo;
MonsterInfo *CardInfo_GetMonster(void *self, s32 index);
MagicInfo *CardInfo_GetMagic(void *self, u16 index);
TrapInfo *CardInfo_GetTrap(void *self, u16 index);
void Anm_SetFrame(void *anm, f32 frame);
void *Anm_GetObj(void *anm);
void Model_SetAnim(void *model, void *animObj);

/* Opens the Card Details page for a card. It picks the picture made for this card and sets the icon parts from
 * the monster, magic or trap data. ownedCount and isNew are only stored for the drawing. */
void CCardInfoWindow_Open(InfoWindow *self, CardRecord *card, s32 ownedCount, u8 isNew) {
    s32 i;

    if (card != NULL && self->isLoaded && card->number < CARD_COUNT) {
        self->isNew = isNew;
        self->ownedCount = ownedCount;
        self->card = card;
        self->thumb = self->thumbs[card->number];
        /* the icons depend on the kind of card: 0 monster, 1 magic, 2 trap */
        self->isMonster = 0;
        switch (card->kind) {
        case 0: {
            MonsterInfo *monster;

            self->isMonster = 1;
            monster = CardInfo_GetMonster(gCardInfo, card->index);
            for (i = 0; i < 3; i++) {
                WindowPart *part = &self->parts[i];

                /* three icons; the wanted picture is a frame of the icon animation (value + 1) */
                switch (i) {
                case 0:
                    Anm_SetFrame(part->anims[0], monster->unk12 + 1);
                    Model_SetAnim(part->model, Anm_GetObj(part->anims[0]));
                    break;
                case 1:
                    Anm_SetFrame(part->anims[0], monster->unk14 + 1);
                    Model_SetAnim(part->model, Anm_GetObj(part->anims[0]));
                    break;
                case 2:
                    /* values from 4 up show the first picture */
                    if (monster->unk18 < 4) {
                        Anm_SetFrame(part->anims[0], monster->unk18 + 1);
                        Model_SetAnim(part->model, Anm_GetObj(part->anims[0]));
                    } else {
                        Anm_SetFrame(part->anims[0], 1.0f);
                        Model_SetAnim(part->model, Anm_GetObj(part->anims[0]));
                    }
                    break;
                }
            }
            break;
        }
        case 1: {
            MagicInfo *magic = CardInfo_GetMagic(gCardInfo, card->index);

            if (magic != NULL) {
                /* magic kinds start at frame 5 of the same animation */
                Anm_SetFrame(self->parts[2].anims[0], magic->kind + 5);
            }
            Model_SetAnim(self->parts[2].model, Anm_GetObj(self->parts[2].anims[0]));
            break;
        }
        case 2: {
            TrapInfo *trap = CardInfo_GetTrap(gCardInfo, card->index);

            if (trap != NULL) {
                /* trap kinds start at frame 12 */
                Anm_SetFrame(self->parts[2].anims[0], trap->kind + 12);
            }
            Model_SetAnim(self->parts[2].model, Anm_GetObj(self->parts[2].anims[0]));
            break;
        }
        }
    }
}
