/* game/menu/story_story_clear_task_part5.c  0x800FD9B4-0x800FD9D0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CStoryClearView_Reset(void *arg0);
void CStoryClearView_Update(void);

/* 800FD9B4 size 0x18 likely: start values | live: ran only where expected */
void CStoryClearView_Reset(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 1;
}

/* 800FD9CC size 0x4 tested: live test: By code: same pattern as CGPClearView, called on every run of CStoryClearMenu_ExecInput outside the key checks. Empty. | was CStoryClearView_OnCancel */
void CStoryClearView_Update(void) {

}
