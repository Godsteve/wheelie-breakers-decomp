/* game/story/menu_profileselectctrl__800A7170.c: ProfileSelectCtrl_Input. Belongs to game/story/menu_profileselectctrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800A7170 size 0x17C tested: reads pad trigger/repeat, moves the cursor, plays 4FB/4FC/4F9; class name invented | live: off returning 1: keys ignored */
#include "wb/story.h"

#pragma push
#pragma dont_inline off /* the original build inlines small helpers */
#pragma always_inline on
#pragma inline_depth(8)
extern void *gGameData;
extern void *g_padManager;
s32 Pad_IsRepeat(void *manager, s32 player, s32 button);
s32 Pad_IsTrig(void *manager, s32 player, s32 button);
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 playParam, f32 volume, f32 pitch);
typedef struct ProfileSelectCtrl {
    void *menuBase; /* 0x00 */
    void *view;     /* 0x04 */
    s32 state;      /* 0x08 */
    s32 unkC;       /* 0x0C */
    s32 cursor;     /* 0x10 */
} ProfileSelectCtrl;
s32 ProfileSelectView_MoveCursor(void *view, s32 button);
s32 ProfileSelectView_IsItemEnabled(void *view, s32 item);
void ProfileSelectView_Update(void *view);

static inline s32 GameData_GetPlayer(void *gameData) {
    return M2C_FIELD(gameData, s32 *, 0x7B38);
}

/* Handles the pad on the profile choice page. Returns 0 when a usable button was chosen with A, otherwise 1. */
s32 ProfileSelectCtrl_Input(ProfileSelectCtrl *self) {
    s32 running = 1;
    s32 moved = 0;
    void *pad = g_padManager;
    s32 player = GameData_GetPlayer(gGameData);


    /* Pad bits: 8 up, 4 down, 1 left, 2 right, 0x800 A, 0x400 B. */
    if (Pad_IsRepeat(pad, player, 8)) {
        self->cursor = ProfileSelectView_MoveCursor(self->view, 8);
        moved = 1;
    } else if (Pad_IsRepeat(pad, player, 4)) {
        self->cursor = ProfileSelectView_MoveCursor(self->view, 4);
        moved = 1;
    } else if (Pad_IsRepeat(pad, player, 1)) {
        self->cursor = ProfileSelectView_MoveCursor(self->view, 1);
        moved = 1;
    } else if (Pad_IsRepeat(pad, player, 2)) {
        self->cursor = ProfileSelectView_MoveCursor(self->view, 2);
        moved = 1;
    } else if (Pad_IsTrig(pad, player, 0x800)) {
        if (ProfileSelectView_IsItemEnabled(self->view, self->cursor)) {
            running = 0;
        }
    /* B is handled by the task. */
    } else if (Pad_IsTrig(pad, player, 0x400)) {
    }
    if (moved) {
        SoundManager_Play(gSoundManager, 0x4FB, NULL, 0, 0, lbl_803B2FA8, 1.0f);
    }
    ProfileSelectView_Update(self->view);
    return running;
}
#pragma pop
