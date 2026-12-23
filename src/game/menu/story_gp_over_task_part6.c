/* game/menu/story_gp_over_task_part6.c  0x800F4D0C-0x800F4D24. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CGPOverView_Reset(void *arg0);
void CGPOverView_Update(void);

/* 800F4D0C size 0x14 likely: start values | live: ran only where expected */
void CGPOverView_Reset(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, s32 *, 0x5C) = 1;
}

/* 800F4D20 size 0x4 tested: live test: Code: it is called at the end of ExecInput on every call, whatever key is pressed. It is empty. | was CGPOverView_OnCancel */
void CGPOverView_Update(void) {

}
