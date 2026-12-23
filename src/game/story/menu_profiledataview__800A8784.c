/* game/story/menu_profiledataview__800A8784.c: ProfileDataView_MoveCursor. Belongs to game/story/menu_profiledataview.c, kept apart because its declarations differ from its neighbours'. */
/* 800A8784 size 0x2B8 tested: changes cursor field, refreshes help text; class name invented | live: off: down does nothing */
#include "wb/story.h"

extern void *gMenuData;
extern void *gGameData;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */

typedef struct SaveSlotName {
    u8 unk0[0x4];
    char name[0x40]; /* 0x4 */
} SaveSlotName;

typedef struct ProfileDataView {
    u8 unk0[0x124];
    s32 cursor; /* 0x124 */
    s32 dialogCursor; /* 0x128 */
    u8 unk12C[0x4];
    s32 dialog; /* 0x130: 1 yes/no, 2 message */
    u8 unk134[0x198];
    char *questionFormat; /* 0x2CC */
    u8 unk2D0[0x4];
    void *helpTexts[2]; /* 0x2D4: empty slot, used slot */
    void *yesNoDialog; /* 0x2DC */
    u8 unk2E0[0x5];
    u8 unk2E5; /* 0x2E5 */
    char question[0x40]; /* 0x2E6 */
} ProfileDataView;

#pragma cplusplus on
extern "C" {
void MenuData_SetHelpText(void *self, void *text);
void SoundManager_Play(void *manager, s32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
s32 GameData_IsSlotUsed(void *self, s32 slot);
SaveSlotName *GameData_GetSlot(void *self, s32 slot);
void *memset(void *dst, s32 value, u32 size);
s32 sprintf(char *dst, const char *format, ...);
void MenuDialogYesNo_SetMessage(void *self, char *text);
void MenuDialogYesNo_SetCursor(void *self, s32 cursor);
s32 MenuDialogYesNo_MoveCursor(void *self, s32 button);
void ProfileDataView_SetButtonState(ProfileDataView *self, s32 button, s32 state);

/* Reacts to a button on the save slot list and returns the new cursor (0 to 4). Up and down move over the
 * slots, left and right move inside the open yes/no question, and 0x4000 asks whether the slot is to be
 * deleted. */
s32 ProfileDataView_MoveCursor(ProfileDataView *self, s32 button) {
    s32 oldCursor = self->cursor;

    switch (button) {
    /* Delete button: only a used slot can be deleted. */
    case 0x4000:
        if (self->dialog == 0) {
            /* An empty slot only plays the refusal sound (0x4FD). */
            if (GameData_IsSlotUsed(gGameData, oldCursor)) {
                self->unk2E5 = 0;
                SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
                self->dialog = 1;
                SaveSlotName *slot = GameData_GetSlot(gGameData, self->cursor);
                /* Put the name of the slot into the question. */
                memset(self->question, 0, sizeof(self->question));
                sprintf(self->question, self->questionFormat, slot->name);
                MenuDialogYesNo_SetMessage(self->yesNoDialog, self->question);
                self->unk2E5 = 0;
                /* The question opens with the cursor on the second button. */
                MenuDialogYesNo_SetCursor(self->yesNoDialog, 1);
                self->dialogCursor = 1;
            } else {
                SoundManager_Play(gSoundManager, 0x4FD, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            }
        }
        break;
    /* Up. */
    case 8:
        if (self->dialog == 0) {
            SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            self->cursor--;
            if (self->cursor < 0) {
                self->cursor += 5;
            }
        }
        break;
    /* Left, only while the question is open. */
    case 1:
        if (self->dialog == 1) {
            self->dialogCursor = MenuDialogYesNo_MoveCursor(self->yesNoDialog, button);
        }
        break;
    /* Down. */
    case 4:
        if (self->dialog == 0) {
            SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            self->cursor++;
            if (self->cursor > 4) {
                self->cursor %= 5;
            }
        }
        break;
    /* Right, only while the question is open. */
    case 2:
        if (self->dialog == 1) {
            self->dialogCursor = MenuDialogYesNo_MoveCursor(self->yesNoDialog, button);
        }
        break;
    }
    if (self->cursor > 4) {
        self->cursor %= 5;
    } else if (self->cursor < 0) {
        self->cursor += 5;
    }
    /* The help line differs between empty (0) and used (1) slots. */
    s32 used = GameData_IsSlotUsed(gGameData, self->cursor);
    MenuData_SetHelpText(gMenuData, self->helpTexts[used]);
    /* Show the old row as idle and the new one as selected. */
    if (oldCursor != self->cursor) {
        ProfileDataView_SetButtonState(self, oldCursor, 1);
        ProfileDataView_SetButtonState(self, self->cursor, 0);
    }
    return self->cursor;
}
}
#pragma cplusplus reset
