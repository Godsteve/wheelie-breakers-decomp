/* game/story/menu_profileview_2.c  0x800A8A3C-0x800A8CEC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"


/* 800A8A3C size 0x2B0 tested: A button by page: list, yes/no, ok | live: off: A does nothing; on: load question */
extern void *gMenuData;
extern void *gGameData;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */

typedef struct SaveSlot {
    u8 unk0[0x2];
    u8 used; /* 0x2 */
    u8 unk3;
    char name[0x40]; /* 0x4 */
} SaveSlot;

typedef struct ProfileDataView {
    u8 unk0[0x124];
    s32 cursor; /* 0x124 */
    s32 dialogCursor; /* 0x128 */
    u8 unk12C[0x4];
    s32 dialog; /* 0x130: 0 none, 1 yes/no, 2 message */
    u8 unk134[0x190];
    char *loadFormat; /* 0x2C4 */
    char *loadedFormat; /* 0x2C8 */
    u8 unk2CC[0x4];
    char *deletedFormat; /* 0x2D0 */
    void *helpTexts[2]; /* 0x2D4: empty slot, used slot */
    void *yesNoDialog; /* 0x2DC */
    void *okDialog; /* 0x2E0 */
    u8 unk2E4[0x1];
    u8 isLoad; /* 0x2E5: the open dialog loads the slot; otherwise it deletes it */
    char message[0x80]; /* 0x2E6 */
    u8 unk366[0xA];
    u8 deciding; /* 0x370 */
} ProfileDataView;

#pragma cplusplus on
extern "C" {
void MenuData_SetHelpText(void *self, void *text);
void SoundManager_Play(void *manager, s32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
s32 GameData_IsSlotUsed(void *self, s32 slot);
SaveSlot *GameData_GetSlot(void *self, s32 slot);
void GameData_SelectSlot(void *self, s32 slot);
SaveSlot *GameData_GetActiveSlot(void *self);
void GameData_ClearActiveSlot(void *self);
void *memset(void *dst, s32 value, u32 size);
s32 sprintf(char *dst, const char *format, ...);
void MenuDialogYesNo_SetMessage(void *self, char *text);
void MenuDialogYesNo_SetCursor(void *self, s32 cursor);
void MenuDialogYesNo_SetButtonState(void *self, s32 button, s32 state);
void MenuDialogOk_SetMessage(void *self, char *text);
void MenuDialogOk_SetButtonState(void *self, s32 button, s32 state);
void ProfileDataView_SetButtonState(ProfileDataView *self, s32 button, s32 state);

/* Returns 0 (stay), 1 (slot loaded), 2 (empty slot chosen) or 3 (slot deleted). */
s32 ProfileDataView_Decide(ProfileDataView *self) {
    self->deciding = 1;
    switch (self->dialog) {
    case 0:
        ProfileDataView_SetButtonState(self, self->cursor, 2);
        if (GameData_IsSlotUsed(gGameData, self->cursor)) {
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            SaveSlot *slot = GameData_GetSlot(gGameData, self->cursor);
            memset(self->message, 0, 0x40);
            sprintf(self->message, self->loadFormat, slot->name);
            MenuDialogYesNo_SetMessage(self->yesNoDialog, self->message);
            self->isLoad = 1;
            MenuDialogYesNo_SetCursor(self->yesNoDialog, 0);
            self->dialogCursor = 0;
        } else {
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            return 2;
        }
        break;
    case 1:
        MenuDialogYesNo_SetButtonState(self->yesNoDialog, self->dialogCursor, 2);
        if (self->dialogCursor == 0) {
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            SaveSlot *slot = GameData_GetSlot(gGameData, self->cursor);
            memset(self->message, 0, sizeof(self->message));
            if (self->isLoad) {
                sprintf(self->message, self->loadedFormat, slot->name);
            } else {
                sprintf(self->message, self->deletedFormat, slot->name);
            }
            MenuDialogOk_SetMessage(self->okDialog, self->message);
        } else {
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        }
        break;
    case 2:
        MenuDialogOk_SetButtonState(self->okDialog, 0, 2);
        if (self->isLoad) {
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            return 1;
        } else {
            SoundManager_Play(gSoundManager, 0x4FC, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            GameData_SelectSlot(gGameData, self->cursor);
            SaveSlot *slot = GameData_GetActiveSlot(gGameData);
            GameData_ClearActiveSlot(gGameData);
            slot->used = 0;
            s32 used = GameData_IsSlotUsed(gGameData, self->cursor);
            MenuData_SetHelpText(gMenuData, self->helpTexts[used]);
            return 3;
        }
    }
    return 0;
}
}
#pragma cplusplus reset
