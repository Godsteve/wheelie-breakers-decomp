/* game/menu/title_opening_part3.c  0x800EBF28-0x800EBF3C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 COpening_IsFinished(s32 *arg0);

/* 800EBF28 size 0x14 proven: state == 5 */
s32 COpening_IsFinished(s32 *arg0) {
    return (*arg0 - 5) == 0;
}
