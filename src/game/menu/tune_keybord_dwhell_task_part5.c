/* game/menu/tune_keybord_dwhell_task_part5.c  0x801184E8-0x80118524. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CKeybordDwhellMenu_Draw(void *arg0);
s32 CKeybordDwhellTask_Draw(void *arg0);

/* 801184E8 size 0x3C proven: vtable slot +68 of RTTI class CKeybordDwhellTask */
s32 CKeybordDwhellTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        CKeybordDwhellMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}
