/* game/story/menu_storyinterctrl_part2.c  0x800BCBA4-0x800BCBAC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 StoryInterCtrl_GetCursor(void *arg0);

/* 800BCBA4 size 0x8 tested: one-field accessor or forwarder used by the task | live: forced value opens the item of that number */
s32 StoryInterCtrl_GetCursor(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14);
}
