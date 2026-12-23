/* game/race2/data_game_data_part8.c  0x80096954-0x80096A4C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 GameData_IsConditionMet(GameData *self, s32 kind, s32 index);

/* 80096954 size 0xF8 proven: kind/arg condition switch */
/* Returns 1 when the player owns something or has reached something. kind chooses what is asked, index which
 * one. */
s32 GameData_IsConditionMet(GameData *self, s32 kind, s32 index) {
    /* These are always allowed. */
    if (kind == 0 && index == 0) {
        return 1;
    }
    if (kind == 15 || kind == 22 || kind == 29 || kind == 37) {
        return 1;
    }
    switch (kind) {
    /* Kind 0: a card, one bit per card. 999 stands for card 0. */
    case 0:
        if (index == 999) {
            index = 0;
        }
        if (self->activeSlot->cardFlags[index / 32] & (1 << (index % 32))) {
            return 1;
        }
        break;
    /* Kind 1: a bike. */
    case 1:
        if (self->activeSlot->ownedBikes & (1 << index)) {
            return 1;
        }
        break;
    /* Kind 8: one progress flag. */
    case 8:
        if (self->activeSlot->progressFlags & 0x2000000) {
            return 1;
        }
        break;
    case 9:
        break;
    }
    return 0;
}
