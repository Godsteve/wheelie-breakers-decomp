/* game/story/menu_optionview__800AE7B0.c: OptionSoundView_MoveCursor. Belongs to game/story/menu_optionview.c, kept apart because its declarations differ from its neighbours'. */
/* 800AE7B0 size 0x250 tested: changes cursor field, refreshes help text; class name invented | live: off: cursor does not move */
#include "wb/story.h"

extern void *gMenuData;

typedef struct SaveSlotSound {
    u8 unk0[0x910];
    s16 volumes[3]; /* 0x910 */
} SaveSlotSound;

typedef struct GameDataFlags {
    u8 unk0[0x7B35];
    u8 changed; /* 0x7B35: settings differ from the save file */
} GameDataFlags;
extern GameDataFlags *gGameData;

typedef struct OptionSoundView {
    u8 unk0[0xFC];
    void *volumeAnm[6]; /* 0x0FC */
    u8 unk114[0xC];
    s32 volumes[3]; /* 0x120: 1 to 10 */
    s32 cursor; /* 0x12C */
    u8 unk130[0xE4];
    void *texts[7]; /* 0x214: 4-6 are the help lines */
    u8 unk230[0x8];
    u8 atMax; /* 0x238 */
    u8 atMin; /* 0x239 */
} OptionSoundView;

#pragma cplusplus on
extern "C" {
void MenuData_SetHelpText(void *self, void *text);
SaveSlotSound *GameData_GetActiveSlot(void *self);
void GameData_ApplyVolume(void *self);
void Anm_SetFrame(void *anm, f32 frame);
void Anm_Stop(void *anm);
void OptionSoundView_SetButtonState(OptionSoundView *self, s32 button, s32 state);

/* Reacts to a button on the sound page and returns the new cursor (0 to 2). Up and down choose the row, left
 * and right change its volume. The new volume is stored in the save slot and is heard at once. */
s32 OptionSoundView_MoveCursor(OptionSoundView *self, s32 button) {
    s32 oldCursor = self->cursor;
    /* Set when the volume was already at its end; the controller then plays no cursor sound. */
    self->atMax = 0;
    self->atMin = 0;
    s32 changed = 0;
    switch (button) {
    /* Up. */
    case 8:
        OptionSoundView_SetButtonState(self, oldCursor, 1);
        self->cursor--;
        break;
    /* Down. */
    case 4:
        OptionSoundView_SetButtonState(self, oldCursor, 1);
        self->cursor++;
        break;
    /* Left: quieter, not below 1. */
    case 1:
        self->volumes[oldCursor]--;
        if (self->volumes[self->cursor] < 1) {
            self->atMin = 1;
            self->volumes[self->cursor] = 1;
        }
        changed = 1;
        break;
    /* Right: louder, not above 10. */
    case 2:
        self->volumes[oldCursor]++;
        if (self->volumes[self->cursor] > 10) {
            self->atMax = 1;
            self->volumes[self->cursor] = 10;
        }
        changed = 1;
        break;
    /* Leaving the page: show the row as pressed. */
    case 0x400:
        OptionSoundView_SetButtonState(self, oldCursor, 2);
        break;
    }
    /* Remember that there is something to save. */
    if (changed) {
        gGameData->changed = 1;
    }
    /* Wrap around. */
    if (self->cursor > 2) {
        self->cursor %= 3;
    } else if (self->cursor < 0) {
        self->cursor += 3;
    }
    if (oldCursor != self->cursor) {
        OptionSoundView_SetButtonState(self, self->cursor, 0);
    }
    /* Show the value on the bar and keep it still. */
    Anm_SetFrame(self->volumeAnm[self->cursor], self->volumes[self->cursor]);
    Anm_Stop(self->volumeAnm[self->cursor]);
    MenuData_SetHelpText(gMenuData, self->texts[self->cursor + 4]);
    /* Store it and apply it. */
    SaveSlotSound *slot = GameData_GetActiveSlot(gGameData);
    slot->volumes[self->cursor] = self->volumes[self->cursor];
    GameData_ApplyVolume(gGameData);
    return self->cursor;
}
}
#pragma cplusplus reset
