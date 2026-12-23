/* game/story/menu_ctuneuptask_part2.c  0x800B6EFC-0x800B6F38. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 CTuneUpTask_Draw(void *arg0);
void TuneUpCtrl_Draw(void *arg0);

/* 800B6EFC size 0x3C proven: RTTI class CTuneUpTask, vtable 8026C228; slot 68 */
s32 CTuneUpTask_Draw(void *arg0) {
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x18);
    if ((temp_r0 != 0) && (temp_r0 == 1)) {
        TuneUpCtrl_Draw(M2C_FIELD(arg0, void **, 0x1C));
    }
    return 0;
}
