/* game/story/menu_profiledataview__800A81E8.c: ProfileDataView_IsDecideFinished. Belongs to game/story/menu_profiledataview.c, kept apart because its declarations differ from its neighbours'. */
/* 800A81E8 size 0x1E4 tested: tests end of the current button anim; class name invented | live: off: after A the button stays white and the question never opens */
#include "wb/story.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
extern void *gGameData;

typedef struct ProfileDataView {
    u8 unk0[0x38];
    void *anims[30]; /* 0x038: 6 per button */
    u8 unkB0[0x60];
    s32 buttonState[5]; /* 0x110 */
    s32 cursor; /* 0x124 */
    s32 dialogCursor; /* 0x128 */
    u8 unk12C[0x4];
    s32 dialog; /* 0x130: 0 none, 1 yes/no, 2 message */
    u8 unk134[0x1A8];
    void *yesNoDialog; /* 0x2DC */
    void *okDialog; /* 0x2E0 */
    u8 unk2E4[0x1];
    u8 isLoad; /* 0x2E5: the open dialog loads the slot; otherwise it deletes it */
    u8 unk2E6[0x8A];
    u8 deciding; /* 0x370 */
} ProfileDataView;

#pragma cplusplus on
extern "C" {
s32 Anm_IsEnd(void *anm);
s32 GameData_IsSlotUsed(void *self, s32 slot);
s32 MenuDialogYesNo_IsButtonAnimEnd(void *self, s32 button);
s32 MenuDialogOk_IsButtonAnimEnd(void *self, s32 button);
void MenuDialogOk_SetButtonState(void *self, s32 button, s32 state);
void ProfileDataView_SetButtonState(ProfileDataView *self, s32 button, s32 state);

static inline s32 ProfileDataView_IsButtonAnimEnd(ProfileDataView *self, s32 button) {
    s32 isEnd = 0;

    switch (self->buttonState[button]) {
    case 0:
        isEnd = Anm_IsEnd(self->anims[button * 6]);
        break;
    case 1:
        isEnd = Anm_IsEnd(self->anims[button * 6 + 2]);
        break;
    case 2:
        Anm_IsEnd(self->anims[button * 6 + 4]);
        isEnd = Anm_IsEnd(self->anims[button * 6 + 5]);
        break;
    }
    return isEnd;
}

/* After a choice, waits for the button animation and then decides what comes next. Returns 1 in the frame in
 * which the animation has ended. dialog: 0 list, 1 yes/no question, 2 message with one button. */
s32 ProfileDataView_IsDecideFinished(ProfileDataView *self) {
    if (self->deciding) {
        switch (self->dialog) {
        case 0:
            if (ProfileDataView_IsButtonAnimEnd(self, self->cursor)) {
                self->deciding = 0;
                /* A used save slot leads to the question; an empty one stays in the list. */
                if (GameData_IsSlotUsed(gGameData, self->cursor)) {
                    self->dialog = 1;
                }
                return 1;
            }
            break;
        case 1:
            if (MenuDialogYesNo_IsButtonAnimEnd(self->yesNoDialog, self->dialogCursor)) {
                self->deciding = 0;
                /* Yes: show the message. No: back to the list. */
                if (self->dialogCursor == 0) {
                    self->dialog = 2;
                    MenuDialogOk_SetButtonState(self->okDialog, 0, 0);
                } else {
                    self->dialog = 0;
                    ProfileDataView_SetButtonState(self, self->cursor, 0);
                }
                return 1;
            }
            break;
        case 2:
            if (MenuDialogOk_IsButtonAnimEnd(self->okDialog, 0)) {
                self->deciding = 0;
                /* Message confirmed: only the page that is not for loading goes back to the list. */
                if (!self->isLoad) {
                    self->dialog = 0;
                    MenuDialogOk_SetButtonState(self->okDialog, 0, 0);
                }
                return 1;
            }
            break;
        }
    }
    return 0;
}
}
#pragma cplusplus reset
