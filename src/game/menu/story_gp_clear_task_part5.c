/* game/menu/story_gp_clear_task_part5.c  0x800F3F64-0x800F3F7C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CGPClearView_Reset(void *arg0);
void CGPClearView_Update(void);

/* 800F3F64 size 0x14 likely: start values | live: ran only where expected */
void CGPClearView_Reset(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 1;
}

/* 800F3F78 size 0x4 tested: live test: By code: called on every run of CGPClearMenu_ExecInput, after and outside all key checks. Empty. | was CGPClearView_OnCancel */
void CGPClearView_Update(void) {

}
