/* game/story/menu_storytitlectrl__800BE8F8.c: StoryTitleCtrl_Input. Belongs to game/story/menu_storytitlectrl.c, kept apart because its declarations differ from its neighbours'. */
/* 800BE8F8 size 0x164 tested: reads pad trigger/repeat, moves the cursor, plays 4FB/4FC/4F9; class name invented | live: off: d-pad and buttons ignored */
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
s32 Pad_IsRepeatRaw(void *manager, s32 player, u32 button);
s32 SoundManager_GetStatus(void *manager, void **handle);
void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);
s32 StoryTitleView_MoveCursor(void *view, s32 button);
void StoryTitleView_Update(void *view);

typedef struct StoryTitleCtrl {
    MenuCtrl menu;   /* 0x00 */
    void *bgmHandle; /* 0x24 */
} StoryTitleCtrl;

static inline s32 GameData_GetPlayer(void *gameData) {
    return M2C_FIELD(gameData, s32 *, 0x7B38);
}

/* Reads the controller for the title screen of a stage. Returns 0 when the player presses the decide button or
 * when the music has come to its end, else 1. */
s32 StoryTitleCtrl_Input(StoryTitleCtrl *self) {
    s32 running = 1;
    void *pad = g_padManager;
    s32 player = GameData_GetPlayer(gGameData);


    /* The directions only refresh the cursor; the view has no choices. */
    if (Pad_IsRepeat(pad, player, 8)) {
        self->menu.cursor = StoryTitleView_MoveCursor(self->menu.view, 8);
    } else if (Pad_IsRepeat(pad, player, 4)) {
        self->menu.cursor = StoryTitleView_MoveCursor(self->menu.view, 4);
    } else if (Pad_IsRepeat(pad, player, 1)) {
        self->menu.cursor = StoryTitleView_MoveCursor(self->menu.view, 1);
    } else if (Pad_IsRepeat(pad, player, 2)) {
        self->menu.cursor = StoryTitleView_MoveCursor(self->menu.view, 2);
    } else if (Pad_IsTrig(pad, player, 0x800)) {
        running = 0;
        /* Decide: fade the music out in 10 frames. */
        SoundManager_Stop(gSoundManager, &self->bgmHandle, 10);
    } else if (Pad_IsRepeatRaw(pad, player, 0x400)) {
    }
    StoryTitleView_Update(self->menu.view);
    /* The music is over: go on without the player. */
    if (SoundManager_GetStatus(gSoundManager, &self->bgmHandle) == 0) {
        running = 0;
    }
    return running;
}
#pragma pop
