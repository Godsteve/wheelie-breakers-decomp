/* game/race2/menu_main_menu_task_part8.c  0x8008C1EC-0x8008C228. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 CMMenuTestTask_OnDraw(void *arg0);
void MainMenu_Draw(void *arg0);

/* 8008C1EC size 0x3C proven: vtable+68 */
s32 CMMenuTestTask_OnDraw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        MainMenu_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}
