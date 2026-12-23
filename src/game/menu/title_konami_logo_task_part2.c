/* game/menu/title_konami_logo_task_part2.c  0x800E68B4-0x800E68C8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CKonamiLogo_ctor(void *arg0);

/* 800E68B4 size 0x14 proven: clears members */
s32 CKonamiLogo_ctor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    return (s32) arg0;
}
