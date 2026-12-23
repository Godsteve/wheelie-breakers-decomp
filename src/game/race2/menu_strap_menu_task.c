/* game/race2/menu_strap_menu_task.c  0x80096A4C-0x80096BC8. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

M2C_UNK Model_Draw(s32);
void Model_SetAlpha(void *arg0, s8 arg1);
void *Model_ctorFile(void *arg0, s32 arg1, s32 arg2);
void *Model_dtor(void *arg0, s32 arg1);
void StrapDisp_Draw(s32 *arg0);
void StrapDisp_Load(s32 *arg0, s32 arg1, s32 arg2);
void StrapDisp_Start(void);
void StrapDisp_ctor(void);
s32 *StrapDisp_dtor(s32 *arg0, s32 arg1);
s32 StrapFiles_GetData(StrapFiles *self, s32 arg1);
s32 StrapMenu_ctor(void *arg0);
void *StrapMenu_dtor(void *self, s32 freeMemory);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 80096A4C size 0x4 likely: empty constructor | live: ran only where expected */
void StrapDisp_ctor(void) {

}

/* 80096A50 size 0x6C proven: frees strap picture */
s32 *StrapDisp_dtor(s32 *arg0, s32 arg1) {
    s32 temp_r3;

    if (arg0 != NULL) {
        temp_r3 = *arg0;
        if (temp_r3 != 0) {
            Model_dtor((void *) temp_r3, 1);
            *arg0 = 0;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}

/* 80096ABC size 0x6C proven: builds strap picture model */
void StrapDisp_Load(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_r31;
    s32 var_r3;

    temp_r31 = StrapFiles_GetData((StrapFiles *) arg1, arg2);
    var_r3 = operator_new(0x34, 0);
    if (var_r3 != 0) {
        var_r3 = Model_ctorFile((void *) var_r3, temp_r31, 0);
    }
    *arg0 = var_r3;
    Model_SetAlpha((void *) var_r3, 0);
}

/* 80096B28 size 0x4 guess: empty | live: ran only where expected */
void StrapDisp_Start(void) {

}

/* 80096B2C size 0x8 likely: draws the picture | live: ran only where expected */
void StrapDisp_Draw(s32 *arg0) {
    Model_Draw(*arg0);
}

/* 80096B34 size 0x18 proven: clears members */
s32 StrapMenu_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    return (s32) arg0;
}

/* 80096B4C size 0x7C proven: deletes display */
/* Destructor of the wrist strap screen. Deletes its two pictures; with freeMemory above 0 the object itself
 * too. */
void *StrapMenu_dtor(void *self, s32 freeMemory) {
    void *dispSlot;
    s32 dispNo;
    s32 *disp;

    if (self != NULL) {
        dispSlot = self;
        dispNo = 0;
        do {
            disp = M2C_FIELD(dispSlot, s32 **, 4);
            if (disp != NULL) {
                StrapDisp_dtor(disp, 1);
                M2C_FIELD(dispSlot, s32 **, 4) = NULL;
            }
            dispNo += 1;
            dispSlot += 4;
        } while (dispNo < 2);
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}
