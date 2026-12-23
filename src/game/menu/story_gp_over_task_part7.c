/* game/menu/story_gp_over_task_part7.c  0x800F4E54-0x800F4E5C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CGPOverView_GetCursor(void *arg0);

/* 800F4E54 size 0x8 likely: returns cursor member | live: ran only where expected */
s32 CGPOverView_GetCursor(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x58);
}
