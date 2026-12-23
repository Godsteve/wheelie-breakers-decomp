/* game/race2/data_game_data__80096134.c: GameData_GetUnlockMessage. Belongs to game/race2/data_game_data.c, kept apart because its declarations differ from its neighbours'. */
/* 80096134 size 0x184 proven: text ids from 80251E18 */
#include "wb/race2.h"

extern TextData *gTextData;
typedef struct UnlockTexts {
    s32 unk0;
    s32 textId[30]; /* 0x4 per unlock */
} UnlockTexts;
extern const UnlockTexts lbl_80251E18[2][17]; /* per game clear flag and unlock kind */
s32 sprintf(char *dst, const char *format, ...);
const char *TextData_GetText(TextData *self, s32 group, s32 sub, s32 id);

/* Returns the text of one unlock message, or NULL if there is none. kindMask chooses the group of messages
 * (lowest bit that is set), index the message in it. */
const char *GameData_GetUnlockMessage(GameData *self, u32 kindMask, s32 index) {
    s32 kind = -1;
    s32 i;
    s32 isCleared;
    s32 needsRacerName;
    u32 textId;
    const char *text;

    /* Find the lowest bit set in the mask. */
    for (i = 0; i < 17; i++) {
        if ((1 << i) & kindMask) {
            kind = i;
            break;
        }
    }
    if (kind >= 0) {
        isCleared = 0;
        needsRacerName = 0;
        /* With this progress flag another table of texts is used. */
        if (self->activeSlot->progressFlags & 0x10000) {
            isCleared = 1;
        }
        if (index >= 0 && index < self->unlockCount) {
            textId = lbl_80251E18[isCleared][kind].textId[self->unlockList[index]];
            /* This text contains a racer name. */
            if (textId == 11007590) {
                needsRacerName = 1;
            }
            /* A text id holds three numbers: group * 1000000 + sub group * 10000 + text number. */
            text = TextData_GetText(gTextData, textId / 1000000, textId / 10000 % 100, textId % 10000);
            /* These two texts contain the name of the player's bike. */
            if (textId == 11007581 || textId == 11007582) {
                sprintf((char *) self->textBuf, text, self->activeSlot->bikeName);
                return (char *) self->textBuf;
            } else if (needsRacerName != 0) {
                sprintf((char *) self->textBuf, text, self->unk7D48);
                return (char *) self->textBuf;
            } else {
                return text;
            }
        }
    }
    return NULL;
}
