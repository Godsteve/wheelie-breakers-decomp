/* game/race2/card_card_info_part2.c  0x8007B604-0x8007BCE8. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 CardInfo_GetCard(CardInfo *self, s32 arg1);
s32 CardInfo_GetCardDescription(CardInfo *self, s32 arg1);
s32 CardInfo_GetCardDetailDescription(CardInfo *self, s32 arg1);
s32 CardInfo_GetCardDetailName(CardInfo *self, s32 arg1);
s32 CardInfo_GetCardDetailTypeLine(CardInfo *self, s32 arg1);
s32 CardInfo_GetCardName(CardInfo *self, s32 arg1);
s32 CardInfo_GetCardShortName(CardInfo *self, s32 arg1);
s32 CardInfo_GetCardTypeLine(CardInfo *self, s32 arg1);
s32 CardInfo_GetDeck(CardInfo *self, s32 arg1);
s32 CardInfo_GetMagic(CardInfo *self, s32 arg1);
s32 CardInfo_GetMonster(CardInfo *self, s32 arg1);
s32 CardInfo_GetPlayerDeck(CardInfo *self, s32 arg1);
s32 CardInfo_GetShot(CardInfo *self, s32 arg1);
s32 CardInfo_GetTrap(CardInfo *self, s32 arg1);
s32 CardInfo_IsReady(CardInfo *self);
void CardInfo_Load(CardInfo *self, s32 arg1);
void CardInfo_Parse(CardInfo *self, void *data, u32 size);
s32 CardInfo_Update(CardInfo *self);
s32 File_GetData(void *arg0);
s32 File_GetSize(void *arg0);
s32 File_GetStatus(void *arg0);
s32 File_IsLoaded(void *arg0);
void *File_ctorPriority(void *arg0, s32 arg1, s32 arg2, s8 arg3);
s32 TextData_GetText(TextData *self, s32 arg1, s32 arg2, s32 arg3);
extern TextData *gTextData;
s32 operator_new(s32 arg0, s32 arg1);

/* 8007B604 size 0x74 proven: opens the given CardInfo path */
void CardInfo_Load(CardInfo *self, s32 arg1) {
    s32 var_r3;

    if (((s32) self->parsed == 0) && ((void *) self->file == NULL)) {
        var_r3 = operator_new(0x10C, 1);
        if (var_r3 != 0) {
            var_r3 = File_ctorPriority((void *) var_r3, arg1, 1, 1);
        }
        self->file = (void *) var_r3;
    }
}

/* 8007B678 size 0xA0 proven: waits for file then parses it */
/* Returns 1 when the card data can be used. The first time the file is found loaded, it is also parsed. Without
 * a file the answer is 1 as well. */
s32 CardInfo_IsReady(CardInfo *self) {
    void *data;
    s32 isReady;

    if (self->parsed != 0) {
        return 1;
    }
    isReady = 0;
    if (self->file != NULL) {
        if (File_IsLoaded(self->file) != 0) {
            isReady = 1;
            self->parsed = 1;
            data = (void *) File_GetData(self->file);
            CardInfo_Parse(self, data, File_GetSize(self->file));
        }
    } else {
        isReady = 1;
    }
    return isReady;
}

/* 8007B718 size 0xB4 likely: returns 1 while file is busy | live: ran only where expected */
/* Returns 1 while the card data is still loading. Parses the data once after loading. */
s32 CardInfo_Update(CardInfo *self) {
    if (self->file != NULL) {
        if (File_GetStatus(self->file) != 0) {
            return 1;
        }
        if (self->header == NULL && self->parsed == 0) {
            if (self->file != NULL && File_IsLoaded(self->file) != 0) {
                void *data;
                self->parsed = 1;
                data = (void *) File_GetData(self->file);
                CardInfo_Parse(self, data, File_GetSize(self->file));
            }
        }
    }
    return 0;
}

/* 8007B7CC size 0x30 proven: index into 0x2C records, count at header+6 */
s32 CardInfo_GetCard(CardInfo *self, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < (s16) self->header->cardCount)) {
        return (s32) &self->cards[arg1];
    }
    return 0;
}

/* 8007B7FC size 0x30 proven: 0x40 records, count at header+8; card type 0 */
s32 CardInfo_GetMonster(CardInfo *self, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < (s16) self->header->monsterCount)) {
        return (s32) (self->monsters + (arg1 << 6));
    }
    return 0;
}

/* 8007B82C size 0x30 proven: 0x20 records, count header+A; card type 1 */
s32 CardInfo_GetMagic(CardInfo *self, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < (s16) self->header->magicCount)) {
        return (s32) (self->magics + (arg1 << 5));
    }
    return 0;
}

/* 8007B85C size 0x30 proven: 0x2C records, count header+C; card type 2 */
s32 CardInfo_GetTrap(CardInfo *self, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < (s16) self->header->trapCount)) {
        return (s32) (self->traps + (arg1 * 0x2C));
    }
    return 0;
}

/* 8007B88C size 0x30 proven: 0x44 records, count header+E; read by the projectile code */
s32 CardInfo_GetShot(CardInfo *self, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < (s16) self->header->shotCount)) {
        return (s32) &self->shots[arg1];
    }
    return 0;
}

/* 8007B8BC size 0x30 proven: 0x4C records, count header+10; +48 is name text id */
s32 CardInfo_GetDeck(CardInfo *self, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < (s16) self->header->deckCount)) {
        return (s32) (self->decks + (arg1 * 0x4C));
    }
    return 0;
}

/* 8007B8EC size 0x28 likely: 0x7A records, 21 entries built after parse | live: ran only where expected */
s32 CardInfo_GetPlayerDeck(CardInfo *self, s32 arg1) {
    if ((arg1 >= 0) && (arg1 < 0x15)) {
        return (s32) &self->playerDecks[arg1];
    }
    return 0;
}

/* 8007B914 size 0x8C tested: live test: text +08: name on the Card Details page (CCardInfoWindow), in lists and dialogs */
s32 CardInfo_GetCardDetailName(CardInfo *self, s32 arg1) {
    CardRecord *temp_r6;

    if ((arg1 < 0) || (arg1 >= (s16) self->header->cardCount)) {
        return 0;
    }
    if ((TextData *) gTextData != NULL) {
        temp_r6 = &self->cards[arg1];
        return TextData_GetText(gTextData, temp_r6->textId08 / 1000000, (temp_r6->textId08 / 10000) % 100, temp_r6->textId08 % 10000);
    }
    return 0;
}

/* 8007B9A0 size 0x8C tested: live test: text +0C: name in the small card box (CCardDetailPanel) and in a race */
s32 CardInfo_GetCardName(CardInfo *self, s32 arg1) {
    CardRecord *temp_r6;

    if ((arg1 < 0) || (arg1 >= (s16) self->header->cardCount)) {
        return 0;
    }
    if ((TextData *) gTextData != NULL) {
        temp_r6 = &self->cards[arg1];
        return TextData_GetText(gTextData, temp_r6->nameTextId / 1000000, (temp_r6->nameTextId / 10000) % 100, temp_r6->nameTextId % 10000);
    }
    return 0;
}

/* 8007BA2C size 0x8C tested: live test: text +10: name in a list row */
s32 CardInfo_GetCardShortName(CardInfo *self, s32 arg1) {
    CardRecord *temp_r6;

    if ((arg1 < 0) || (arg1 >= (s16) self->header->cardCount)) {
        return 0;
    }
    if ((TextData *) gTextData != NULL) {
        temp_r6 = &self->cards[arg1];
        return TextData_GetText(gTextData, temp_r6->textId10 / 1000000, (temp_r6->textId10 / 10000) % 100, temp_r6->textId10 % 10000);
    }
    return 0;
}

/* 8007BAB8 size 0x8C tested: live test: text +18: description on the Card Details page (CCardInfoWindow) */
s32 CardInfo_GetCardDetailDescription(CardInfo *self, s32 arg1) {
    CardRecord *temp_r6;

    if ((arg1 < 0) || (arg1 >= (s16) self->header->cardCount)) {
        return 0;
    }
    if ((TextData *) gTextData != NULL) {
        temp_r6 = &self->cards[arg1];
        return TextData_GetText(gTextData, temp_r6->textId18 / 1000000, (temp_r6->textId18 / 10000) % 100, temp_r6->textId18 % 10000);
    }
    return 0;
}

/* 8007BB44 size 0x8C tested: live test: text +1C: type line on the Card Details page (CCardInfoWindow) */
s32 CardInfo_GetCardDetailTypeLine(CardInfo *self, s32 arg1) {
    CardRecord *temp_r6;

    if ((arg1 < 0) || (arg1 >= (s16) self->header->cardCount)) {
        return 0;
    }
    if ((TextData *) gTextData != NULL) {
        temp_r6 = &self->cards[arg1];
        return TextData_GetText(gTextData, temp_r6->textId1C / 1000000, (temp_r6->textId1C / 10000) % 100, temp_r6->textId1C % 10000);
    }
    return 0;
}

/* 8007BBD0 size 0x8C tested: live test: text +20: type line in the small card box (CCardDetailPanel) */
s32 CardInfo_GetCardTypeLine(CardInfo *self, s32 arg1) {
    CardRecord *temp_r6;

    if ((arg1 < 0) || (arg1 >= (s16) self->header->cardCount)) {
        return 0;
    }
    if ((TextData *) gTextData != NULL) {
        temp_r6 = &self->cards[arg1];
        return TextData_GetText(gTextData, temp_r6->textId20 / 1000000, (temp_r6->textId20 / 10000) % 100, temp_r6->textId20 % 10000);
    }
    return 0;
}

/* 8007BC5C size 0x8C tested: live test: text +24: description in the small card box (CCardDetailPanel) and in a race */
s32 CardInfo_GetCardDescription(CardInfo *self, s32 arg1) {
    CardRecord *temp_r6;

    if ((arg1 < 0) || (arg1 >= (s16) self->header->cardCount)) {
        return 0;
    }
    if ((TextData *) gTextData != NULL) {
        temp_r6 = &self->cards[arg1];
        return TextData_GetText(gTextData, temp_r6->descriptionTextId / 1000000, (temp_r6->descriptionTextId / 10000) % 100, temp_r6->descriptionTextId % 10000);
    }
    return 0;
}
