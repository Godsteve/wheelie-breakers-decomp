/* game/story/menu_storyctrl_part3.c  0x800B941C-0x800B942C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 StoryCtrl_GetCursor(void *arg0);
u8 StoryCtrl_IsDeciding(void *arg0);

/* 800B941C size 0x8 tested: one-field accessor or forwarder used by the task | live: forced value opens the item of that number */
s32 StoryCtrl_GetCursor(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x10);
}

/* 800B9424 size 0x8 tested: one-field accessor or forwarder used by the task | live: =1: B is ignored */
u8 StoryCtrl_IsDeciding(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x1C);
}
