/* game/menu/story_gp_over_task.c  0x800F4078-0x800F4104. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CGPOverMenu_ctor(void *arg0, s32 arg1);
void *CGPOverMenu_dtor(void *arg0, s32 arg1);
s32 *CGPOverView_dtor(s32 *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800F4078 size 0x20 tested: clears members | live: task created from the main menu with CGame..Task_ctor(p,2): one call from the task Init, the object then goes to Start, Exec, Draw */
s32 CGPOverMenu_ctor(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x20) = arg1;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s8 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x15) = 0;
    return (s32) arg0;
}

/* 800F4098 size 0x6C tested: frees members then delete | live: one call with flag 1 on the same object when the screen is left with OK */
void *CGPOverMenu_dtor(void *arg0, s32 arg1) {
    s32 *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, s32 **, 4);
        if (temp_r3 != NULL) {
            CGPOverView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, s32 **, 4) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
