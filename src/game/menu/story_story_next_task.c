/* game/menu/story_story_next_task.c  0x8011D80C-0x8011D8B8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CStoryNextMenu_ctor(void *arg0);
void *CStoryNextMenu_dtor(void *arg0, s32 arg1);
void *CStoryNextView_dtor(void *arg0, s32 arg1);
void *MenuDialogOk_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8011D80C size 0x24 tested: clears members | live: task created from the main menu with CGame..Task_ctor(p,2): one call from the task Init, the object then goes to Start, Exec, Draw */
s32 CStoryNextMenu_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x18) = 0;
    M2C_FIELD(arg0, s8 *, 0x19) = 0;
    return (s32) arg0;
}

/* 8011D830 size 0x88 tested: frees members then delete | live: one call with flag 1 on the same object when the screen is left with OK */
void *CStoryNextMenu_dtor(void *arg0, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            CStoryNextView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        temp_r3_2 = M2C_FIELD(arg0, void **, 8);
        if (temp_r3_2 != NULL) {
            MenuDialogOk_dtor(temp_r3_2, 1);
            M2C_FIELD(arg0, void **, 8) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
