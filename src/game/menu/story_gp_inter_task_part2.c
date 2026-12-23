/* game/menu/story_gp_inter_task_part2.c  0x800F1488-0x800F1494. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CGPInterMenu_GetResult(void *arg0);
void CGPInterView_ctor(void);

/* 800F1488 size 0x8 tested: returns result member | live: forced to 2 with the cursor on Tune-up Mode: OK goes to the main menu (Exit Grand Prix Mode) instead of Tune-up */
s32 CGPInterMenu_GetResult(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14);
}

/* 800F1490 size 0x4 guess: empty | live: ran only where expected */
void CGPInterView_ctor(void) {

}
