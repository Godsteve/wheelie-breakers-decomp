/* game/story/menu_grandprixview__800C1950.c: GrandprixView_MoveCursor. Belongs to game/story/menu_grandprixview.c, kept apart because its declarations differ from its neighbours'. */
/* 800C1950 size 0x17C tested: changes cursor field, refreshes help text; class name invented | live: off: the cursor stays when the d-pad is pressed */
#include "wb/story.h"

typedef struct CupView {
    u8 unk0[0x4A0];
    s32 cursor;                 /* 0x4A0 */
    s32 visible;                /* 0x4A4 */
    u8 unk4A8[0x100];
    const char *texts[8];       /* 0x5A8 the last four are the help lines */
    s32 isCupCleared[4];        /* 0x5C8 */
    s32 isCupOpen[4];           /* 0x5D8 */
    s32 isStageCleared[4][5];   /* 0x5E8 */
    void *guide;                /* 0x638 */
    f32 widthScale;             /* 0x63C */
    void *newMarks[4];          /* 0x640 */
    u8 isNew[4];                /* 0x650 */
} CupView;
typedef struct SaveSlot {
    u8 unk0[0x9C0];
    u32 newCups;                /* 0x9C0 one bit per cup that was not looked at yet */
} SaveSlot;
typedef struct GameData {
    u8 unk0[0x7B35];
    u8 modified;                /* 0x7B35 */
} GameData;
extern GameData *gGameData;
extern void *gMenuData;
SaveSlot *GameData_GetActiveSlot(GameData *self);
void GameData_SetGrandPrix(GameData *self, s32 cup);
void MenuData_SetHelpText(void *self, const char *text);
void GrandprixView_SetButtonState(CupView *self, s32 button, s32 state);

/* Moves the cursor of the Grand Prix menu up (8) or down (4) and returns it, 0 to 3. With the decide button
 * (0x800) on an open cup it sets up that cup and returns -1. */
s32 GrandprixView_MoveCursor(CupView *self, s32 buttons) {
    s32 old = self->cursor;

    switch (buttons) {
    case 8:
        self->cursor--;
        break;
    case 4:
        self->cursor++;
        break;
    /* A closed cup falls through to the normal end. */
    case 0x800:
        if (self->isCupOpen[old]) {
            GameData_SetGrandPrix(gGameData, old);
            return -1;
        }
        break;
    }
    /* Wrap around. */
    if (self->cursor > 3) {
        self->cursor = self->cursor % 4;
    } else if (self->cursor < 0) {
        self->cursor += 4;
    }
    if (self->isCupOpen[self->cursor] && self->isNew[self->cursor]) {
        /* The cursor has reached a new cup: it is no longer new in the save slot. */
        u32 mask = 1 << self->cursor;

        mask = ~mask;
        GameData_GetActiveSlot(gGameData)->newCups &= mask;
        gGameData->modified = 1;
    }
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 4]);
    /* The old button becomes idle, the new one selected. */
    if (old != self->cursor) {
        GrandprixView_SetButtonState(self, old, 1);
        GrandprixView_SetButtonState(self, self->cursor, 0);
    }
    return self->cursor;
}
