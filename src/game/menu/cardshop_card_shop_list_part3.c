/* game/menu/cardshop_card_shop_list_part3.c  0x800C9A18-0x800C9AB0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800C9A18 size 0x98 tested: clears save bit +9dc and sets save-dirty flag | live: moving to a card clears its bit at save slot +9DC; off: bit stays */
typedef struct SaveSlotNewCards {
    /* 0x000 */ u8 unk0[0x9DC];
    /* 0x9DC */ u32 newCards[4];
} SaveSlotNewCards;

typedef struct GameDataDirty {
    /* 0x0000 */ u8 unk0[0x7B35];
    /* 0x7B35 */ u8 modified;
} GameDataDirty;

extern GameDataDirty *gGameData;
SaveSlotNewCards *GameData_GetActiveSlot(GameDataDirty *self);

/* Clears the bit that marks a card as new in the save slot and notes that there is something to save. This is
 * what happens with isNew = 0. */
void CCardShopList_ClearNew(void *self, u32 cardId, s32 isNew) {
    SaveSlotNewCards *slot;
    s32 mask;
    s32 word;
    s32 i;

    if (cardId < 126) {
        slot = GameData_GetActiveSlot(gGameData);
        mask = 1;
        word = 0;
        /* Find the word and the bit of the card. */
        for (i = 0; i < (s32)cardId; i++) {
            mask <<= 1;
            if (mask == 0) {
                mask = 1;
                word++;
            }
        }
        /* Without this step the mask holds only the one bit, so the line below would clear all other marks of the word. */
        if (isNew == 0) {
            mask = ~mask;
            gGameData->modified = 1;
        }
        slot->newCards[(u8)word] &= mask;
    }
}
