/* game/story/menu_profileview_2__800A8CEC.c: ProfileDataView_Cancel. Belongs to game/story/menu_profileview_2.c, kept apart because its declarations differ from its neighbours'. */
/* 800A8CEC size 0xA8 tested: B button by page | live: off: B leaves the question open; on: it closes */
#include "wb/story.h"

extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 fadeFrames, f32 volume, f32 pitch);

typedef struct ProfileDataView {
    u8 unk0[0x124];
    s32 cursor; /* 0x124 */
    u8 unk128[8];
    s32 page;   /* 0x130 */
} ProfileDataView;
void ProfileDataView_SetButtonState(ProfileDataView *self, s32 button, s32 state);

/* Handles the cancel button. With only the list open (+130 is 0) it returns 0, which means the screen is to
 * close. With the yes/no question open (1) it closes the question and returns 1; with the message open (2) it
 * does nothing and returns 1. */
s32 ProfileDataView_Cancel(ProfileDataView *self) {
    switch (self->page) {
    case 0:
        SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        return 0;
    case 1:
        SoundManager_Play(gSoundManager, 0x4F9, NULL, 0, 0, lbl_803B2FA8, 1.0f);
        /* Back to the list, with the row at the cursor selected again. */
        self->page = 0;
        ProfileDataView_SetButtonState(self, self->cursor, 0);
        break;
    }
    return 1;
}
