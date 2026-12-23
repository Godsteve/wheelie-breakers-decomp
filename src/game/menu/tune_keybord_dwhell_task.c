/* game/menu/tune_keybord_dwhell_task.c  0x80117D94-0x80117E20. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CKeyboardWindow_dtor(CKeyboardWindow *self, s32 arg1);
s32 CKeybordDwhellMenu_ctor(void *arg0, s8 arg1);
void *CKeybordDwhellMenu_dtor(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 80117D94 size 0x20 tested: clears members | live: one call each time the screen opens, the object goes to Start, Exec, Draw and the dtor */
s32 CKeybordDwhellMenu_ctor(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x22) = arg1;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s8 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x15) = 0;
    return (s32) arg0;
}

/* 80117DB4 size 0x6C tested: frees members then delete | live: one call when the screen is left, same object, delete flag 1 */
void *CKeybordDwhellMenu_dtor(void *arg0, s32 arg1) {
    CKeyboardWindow *temp_r3;

    if (arg0 != NULL) {
        temp_r3 = M2C_FIELD(arg0, CKeyboardWindow **, 4);
        if (temp_r3 != NULL) {
            CKeyboardWindow_dtor(temp_r3, 1);
            M2C_FIELD(arg0, CKeyboardWindow **, 4) = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) arg0);
        }
    }
    return arg0;
}
