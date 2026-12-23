/* game/menu/tune_dekki_tune_menu_part3.c  0x800D77D8-0x800D79CC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"


/* 800D77D8 size 0x1F4 tested: live test: By code: it tests only owned and new ready-made decks (18 bits) and the 10 isRecipeNew bytes; no card bits are read. I did not repeat the live test. | was CDekkiTuneMenu_HasNewCard */
typedef struct SaveSlot {
    u8 unk0[0x3A0];
    u32 ownedDecks;                  /* 0x3A0 one bit per ready-made deck that is owned */
    u8 unk3A4[0x618];
    u32 newDecks;               /* 0x9BC one bit per deck that was not looked at yet */
    u8 unk9C0[0x34];
    u8 isRecipeNew[10];         /* 0x9F4 */
} SaveSlot;
extern void *gGameData;
SaveSlot *GameData_GetActiveSlot(void *self);

/* Returns 1 when the player has a deck recipe that was not looked at yet, among the 18 ready-made decks or the
 * 10 own recipes. It controls the NEW mark in the menu. */
s32 CDekkiTuneMenu_HasNewRecipe(void *self) {
    SaveSlot *slot = GameData_GetActiveSlot(gGameData);
    s32 i;
    u32 bit;

    for (i = 0; i < 18; i++) {
        bit = 1 << i;
        /* owned and still marked as new */
        if ((slot->ownedDecks & bit) && (slot->newDecks & bit)) {
            return 1;
        }
    }
    for (i = 0; i < 10; i++) {
        if (slot->isRecipeNew[i] == 1) {
            return 1;
        }
    }
    return 0;
}
