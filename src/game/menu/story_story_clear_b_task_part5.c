/* game/menu/story_story_clear_b_task_part5.c  0x800FE50C-0x800FE528. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CStoryClearBView_Reset(void *arg0);
void CStoryClearBView_Update(void);

/* 800FE50C size 0x18 likely: start values | live: ran only where expected */
void CStoryClearBView_Reset(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 1;
}

/* 800FE524 size 0x4 tested: live test: Code: it is called at the end of ExecInput on every call, whatever key is pressed. CGPClearView_OnCancel (800F3F78) and CStoryClearView_OnCancel (800FD9CC) belong to the same family and sho */
void CStoryClearBView_Update(void) {

}
