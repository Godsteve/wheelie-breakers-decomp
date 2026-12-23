/* game/menu/story_story_clear_b_task_part6.c  0x800FE5D0-0x800FE5D8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CStoryClearBView_GetCursor(void *arg0);

/* 800FE5D0 size 0x8 likely: returns cursor member | live: ran only where expected */
s32 CStoryClearBView_GetCursor(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x18);
}
