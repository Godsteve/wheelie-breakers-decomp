/* game/story/menu_storytitleview_part2.c  0x800BF1AC-0x800BF1B4. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 StoryTitleView_MoveCursor(void *arg0);

/* 800BF1AC size 0x8 likely: changes cursor field, refreshes help text; class name invented | live: ran only where expected */
s32 StoryTitleView_MoveCursor(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x144);
}
