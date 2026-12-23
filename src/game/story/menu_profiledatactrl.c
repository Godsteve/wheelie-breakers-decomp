/* game/story/menu_profiledatactrl.c  0x800A8F28-0x800A8FB8. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 ProfileDataCtrl_ctor(void *arg0, s8 arg1);
void *ProfileDataCtrl_dtor(void *arg0, s32 arg1);
void *ProfileDataView_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800A8F28 size 0x24 tested: clears fields, called by CProfileDataTask_Init; class name invented | live: create or delete once per screen, same address */
s32 ProfileDataCtrl_ctor(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x1C) = arg1;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s8 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x15) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    return (s32) arg0;
}

/* 800A8F4C size 0x6C tested: deletes the view, then itself; class name invented | live: create or delete once per screen, same address */
void *ProfileDataCtrl_dtor(void *arg0, s32 arg1) {
    void *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            ProfileDataView_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
