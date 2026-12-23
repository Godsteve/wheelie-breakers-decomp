/* game/menu/system_dvd_err_task_part2.c  0x8011B3A4-0x8011B3C0. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CDVDErrTask_ExecChild(void);
s32 CDVDErrTask_IsError(void *arg0);

/* 8011B3A4 size 0x8 proven: vtable slot +70 of RTTI class CDVDErrTask */
s32 CDVDErrTask_ExecChild(void) {
    return 0;
}

/* 8011B3AC size 0x14 proven: +14 != 0 */
s32 CDVDErrTask_IsError(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14) != 0;
}
