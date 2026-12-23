/* game/race2/data_game_data__80094288.c: GameData_SetPlayerDeck. Belongs to game/race2/data_game_data.c, kept apart because its declarations differ from its neighbours'. */
/* 80094288 size 0x364 proven: writes racer deck from profile */
#include "wb/race2.h"

typedef struct DeckCards { s16 id[25]; } DeckCards;
typedef struct RaceDeck {
    s16 id; /* 0x0 */
    DeckCards cards; /* 0x2 */
    s16 cardCount; /* 0x34 */
    u16 unk36; /* 0x36 */
    u16 unk38; /* 0x38 */
} RaceDeck; /* size 0x3A */
typedef struct NamedDeck {
    u16 name[0x20]; /* 0x0 */
    RaceDeck deck; /* 0x40 */
} NamedDeck; /* size 0x7A */
typedef struct ProfileDecks {
    u8 unk0[0x3A4];
    NamedDeck deck[10]; /* 0x3A4 */
    u8 unk868[4];
} ProfileDecks; /* size 0x86C */
typedef struct DeckView {
    u8 unk0[0x3258];
    RaceDeck racerDeck[8]; /* 0x3258 */
    u8 unk3428[0x70];
    s16 racerDeckIndex[4]; /* 0x3498 */
    u8 unk34A0[0x18];
    s32 playerPad[4]; /* 0x34B8 */
    u8 unk34C8[0x10C];
    ProfileDecks profile[4]; /* 0x35D4 */
    u8 unk5784[4];
    NamedDeck remoteDeck[4]; /* 0x5788 */
} DeckView;
extern CardInfo *gCardInfo;
NamedDeck *CardInfo_GetPlayerDeck(CardInfo *self, s32 index);

/* Chooses the deck of a player for the race. With fromProfile it is one of the decks in his profile, or the
 * remote deck when deckIndex is negative; otherwise it is a fixed deck from the card data. */
void GameData_SetPlayerDeck(DeckView *self, s32 player, s32 deckIndex, s32 fromProfile) {
    /* Profiles belong to a pad, not to the place in the race. */
    s32 pad = self->playerPad[player];

    if (fromProfile != 0) {
        if (deckIndex < 0) {
            NamedDeck *deck = &self->remoteDeck[pad];
            self->racerDeck[player].id = deck->deck.id;
            self->racerDeck[player].cards = deck->deck.cards;
            self->racerDeck[player].cardCount = deck->deck.cardCount;
            self->racerDeck[player].unk36 = deck->deck.unk36;
            self->racerDeck[player].unk38 = deck->deck.unk38;
        } else {
            self->racerDeck[player].id = self->profile[pad].deck[deckIndex].deck.id;
            self->racerDeck[player].cards = self->profile[pad].deck[deckIndex].deck.cards;
            self->racerDeck[player].cardCount = self->profile[pad].deck[deckIndex].deck.cardCount;
            self->racerDeck[player].unk36 = self->profile[pad].deck[deckIndex].deck.unk36;
            self->racerDeck[player].unk38 = self->profile[pad].deck[deckIndex].deck.unk38;
        }
    } else {
        /* Fixed deck: its number is remembered too. */
        NamedDeck *deck = CardInfo_GetPlayerDeck(gCardInfo, deckIndex);
        self->racerDeck[player].id = deck->deck.id;
        self->racerDeck[player].cards = deck->deck.cards;
        self->racerDeck[player].cardCount = deck->deck.cardCount;
        self->racerDeck[player].unk36 = deck->deck.unk36;
        self->racerDeck[player].unk38 = deck->deck.unk38;
        self->racerDeckIndex[player] = deckIndex;
    }
}
