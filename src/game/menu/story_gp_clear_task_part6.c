/* game/menu/story_gp_clear_task_part6.c  0x800F4070-0x800F4078. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CGPClearView_GetCursor(void *arg0);

/* 800F4070 size 0x8 likely: returns cursor member | live: ran only where expected */
s32 CGPClearView_GetCursor(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x78);
}
