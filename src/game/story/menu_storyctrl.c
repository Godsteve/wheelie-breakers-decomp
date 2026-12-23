/* game/story/menu_storyctrl.c  0x800B90CC-0x800B9150. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 StoryCtrl_ctor(void *arg0);
void *StoryCtrl_dtor(void *arg0, s32 arg1);
void *StoryView_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800B90CC size 0x18 tested: clears fields, called by CStoryTask_Init; class name invented | live: off: the fields of the new object keep the fill value 4C */
s32 StoryCtrl_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s8 *, 0x14) = 0;
    return (s32) arg0;
}

/* 800B90E4 size 0x6C tested: deletes the view, then itself; class name invented | live: off: the object is not taken apart when the screen is left (members and memory stay) */
void *StoryCtrl_dtor(void *arg0, s32 arg1) {
    void *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 8);
        if (temp_r3 != NULL) {
            StoryView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 8) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
