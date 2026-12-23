/* game/story/menu_profileselectctrl.c  0x800A6F7C-0x800A7004. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 ProfileSelectCtrl_ctor(void *arg0);
void *ProfileSelectCtrl_dtor(void *arg0, s32 arg1);
void *ProfileSelectView_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800A6F7C size 0x1C tested: clears fields, called by CProfileSelectTask_Init; class name invented | live: create or delete once per screen, same address */
s32 ProfileSelectCtrl_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s8 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x15) = 0;
    return (s32) arg0;
}

/* 800A6F98 size 0x6C tested: deletes the view, then itself; class name invented | live: create or delete once per screen, same address */
void *ProfileSelectCtrl_dtor(void *arg0, s32 arg1) {
    void *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            ProfileSelectView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
