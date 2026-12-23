/* game/race2/menu_title_task_part3.c  0x80089F24-0x80089FA4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *TitleDisp_dtor(void *arg0, s32 arg1);
s32 Title_ctor(void *arg0);
void *Title_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 80089F24 size 0x14 proven: clears members */
s32 Title_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    return (s32) arg0;
}

/* 80089F38 size 0x6C proven: deletes display and files */
void *Title_dtor(void *arg0, s32 arg1) {
    void *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r3 != NULL) {
            TitleDisp_dtor(temp_r3, 1);
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
