/* game/story/menu_storyselectctrl_part2.c  0x800B9DF4-0x800B9DFC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

u8 StorySelectCtrl_IsDeciding(void *arg0);

/* 800B9DF4 size 0x8 tested: one-field accessor or forwarder used by the task | live: =1: B is ignored */
u8 StorySelectCtrl_IsDeciding(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x21);
}
