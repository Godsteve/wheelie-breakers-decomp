/* game/menu/tune_test_riding_part3.c  0x800DF258-0x800DF260. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CTestRidingView_SetCourseName(void *arg0, s32 arg1);

/* 800DF258 size 0x8 tested: stores string +48 | live: off while pressing right: picture changes to City - Bay Area, the button keeps "Facility" */
void CTestRidingView_SetCourseName(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x48) = arg1;
}
