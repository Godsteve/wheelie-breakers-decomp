/* game/engine/system_home_button_part3.c  0x8002372C-0x80023740. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 HomeButton_IsOpen(s32 *arg0);

/* 8002372C size 0x14 proven: state == 2 */
s32 HomeButton_IsOpen(s32 *arg0) {
    return (*arg0 - 2) == 0;
}
