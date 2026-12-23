/* game/race2/race_hud_race_card_hud__80084930.c: RaceCardHud_SetSelectedCardText. Belongs to game/race2/race_hud_race_card_hud.c, kept apart because its declarations differ from its neighbours'. */
/* 80084930 size 0x134 proven: gets name + description text of the selected card */
#include "wb/race2.h"

#pragma use_lmw_stmw off
extern CardInfo *gCardInfo;
extern TextData *gTextData;
CardRecord *CardInfo_GetCard(CardInfo *self, s32 card);
const char *CardInfo_GetCardName(CardInfo *self, s32 card);
const char *CardInfo_GetCardDescription(CardInfo *self, s32 card);
s16 *CardInfo_GetMonster(CardInfo *self, s32 index);
const char *TextData_GetText(TextData *self, s32 group, s32 sub, s32 id);
s32 sprintf(char *dst, const char *format, ...);
char *strcat(char *dst, const char *src);
extern const char lbl_80250480[]; /* "%s %s " */

/* Chooses the card whose text is shown and prepares name and description. A negative number switches the text
 * off. */
void RaceCardHud_SetSelectedCardText(RaceCardHud *self, s32 card) {
    if (card < 0) {
        self->textState = 0;
    } else {
        CardInfo *cardInfo;
        CardRecord *record;
        const char *description;

        self->textState = 1;
        self->textCard = card;
        /* The text stands still for 60 frames before it scrolls. */
        self->textWait = 60.0f;
        self->unk614 = 0.0f;
        self->textScroll = 0.0f;
        self->unk61C = 0;
        cardInfo = gCardInfo;
        record = CardInfo_GetCard(cardInfo, card);
        self->nameText = (void *) CardInfo_GetCardName(cardInfo, card);
        self->textBuf[0] = 0;
        /* Monster card: put two texts in front of the description. They are in text file 30, group 0, from 900 on; the first number of the monster record selects a set of 3. */
        if (record->type == 0) {
            s16 *monster = CardInfo_GetMonster(cardInfo, (u16) record->subIndex);
            TextData *textData = gTextData;
            const char *type = TextData_GetText(textData, 30, 0, *monster * 3 + 901);
            sprintf((char *) self->textBuf, lbl_80250480, TextData_GetText(textData, 30, 0, *monster * 3 + 900), type);
        }
        description = CardInfo_GetCardDescription(cardInfo, card);
        if (description != NULL) {
            strcat((char *) self->textBuf, description);
        }
    }
}
