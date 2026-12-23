/* game/race2/card_card_info__8007BCE8.c: CardInfo_Parse. Belongs to game/race2/card_card_info.c, kept apart because its declarations differ from its neighbours'. */
/* 8007BCE8 size 0x1D0 proven: sets the six table pointers from header counts and builds player decks */
#include "wb/race2.h"

/* one deck of the card file */
typedef struct DeckRecord {
    s16 id; /* 0x0 */
    s16 cards[25]; /* 0x2 */
    s16 unk34; /* 0x34 */
    u8 unk36[0x12];
    u32 nameId; /* 0x48 text number, FFGGNNNN in decimal */
} DeckRecord; /* size 0x4C */
extern void *gTextData;
extern s32 sPlayerDeckIndex[21];
void *operator_new_array(u32 size, s32 heap);
const char *TextData_GetText(void *self, s32 file, s32 group, s32 index);
char *strcpy(char *dst, const char *src);
u32 strlen(const char *str);

/* finds the tables of the loaded card file and copies the 21 fixed decks listed in sPlayerDeckIndex */
void CardInfo_Parse(CardInfo *self, CardInfoHeader *file, u32 size) {
    u8 *p;
    s32 i;
    s32 j;

    self->header = file;
    p = (u8 *) file + 0x14;
    self->cards = (CardRecord *) p;
    p += file->cardCount * 0x2C;
    self->monsters = p;
    p += file->monsterCount * 0x40;
    self->magics = p;
    p += file->magicCount * 0x20;
    self->traps = p;
    p += file->trapCount * 0x2C;
    self->shots = (ShotRecord *) p;
    p += file->shotCount * 0x44;
    self->decks = p;
    self->playerDecks = operator_new_array(21 * sizeof(PlayerDeck), 0);
    for (i = 0; i < 21; i++) {
        s32 deck = sPlayerDeckIndex[i];
        u32 nameId = ((DeckRecord *) self->decks)[deck].nameId;
        const char *name = TextData_GetText(gTextData, nameId / 1000000, nameId / 10000 % 100, nameId % 10000);

        strlen(name);
        strcpy(self->playerDecks[i].name, name);
        self->playerDecks[i].id = ((DeckRecord *) self->decks)[deck].id;
        self->playerDecks[i].cardCount = 0;
        for (j = 0; j < 25; j++) {
            self->playerDecks[i].cards[j] = ((DeckRecord *) self->decks)[deck].cards[j];
            if (self->playerDecks[i].cards[j] >= 0) {
                self->playerDecks[i].cardCount++;
            }
        }
        self->playerDecks[i].unk76 = ((DeckRecord *) self->decks)[deck].unk34;
        self->playerDecks[i].unk78 = -1;
    }
}
