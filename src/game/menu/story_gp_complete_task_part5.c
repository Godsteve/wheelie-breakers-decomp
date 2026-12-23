/* game/menu/story_gp_complete_task_part5.c  0x800F3308-0x800F3320. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CGPCompleteView_Reset(void *arg0);
void CGPCompleteView_Update(void);

/* 800F3308 size 0x14 likely: start values | live: ran only where expected */
void CGPCompleteView_Reset(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 1;
}

/* 800F331C size 0x4 tested: live test: Code: it is called at the end of ExecInput on every call, whatever key is pressed. It is empty and fits CGPInterView_Update. | was CGPCompleteView_OnCancel */
void CGPCompleteView_Update(void) {

}
