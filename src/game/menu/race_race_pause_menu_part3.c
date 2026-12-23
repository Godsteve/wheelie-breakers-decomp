/* game/menu/race_race_pause_menu_part3.c  0x800EA718-0x800EA818. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CRacePauseMenu_SetType(void *arg0, s32 arg1);

/* 800EA718 size 0x100 proven: copies item set 0 or 1 to current members */
void CRacePauseMenu_SetType(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(arg0, s32 *, 0x30);
        M2C_FIELD(arg0, s32 *, 0x2C) = (s32) M2C_FIELD(arg0, s32 *, 0x40);
        M2C_FIELD(arg0, s32 *, 0xE8) = (s32) M2C_FIELD(arg0, s32 *, 0xEC);
        M2C_FIELD(arg0, s32 *, 0x170) = (s32) M2C_FIELD(arg0, s32 *, 0x1A4);
        M2C_FIELD(arg0, s32 *, 0x174) = (s32) M2C_FIELD(arg0, s32 *, 0x1A8);
        M2C_FIELD(arg0, s32 *, 0x184) = (s32) M2C_FIELD(arg0, s32 *, 0x1B8);
        M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(arg0, s32 *, 0x1AC);
        M2C_FIELD(arg0, s32 *, 0x188) = (s32) M2C_FIELD(arg0, s32 *, 0x1BC);
        M2C_FIELD(arg0, s32 *, 0x17C) = (s32) M2C_FIELD(arg0, s32 *, 0x1B0);
        M2C_FIELD(arg0, s32 *, 0x18C) = (s32) M2C_FIELD(arg0, s32 *, 0x1C0);
        M2C_FIELD(arg0, s32 *, 0x180) = (s32) M2C_FIELD(arg0, s32 *, 0x1B4);
        M2C_FIELD(arg0, s32 *, 0x190) = (s32) M2C_FIELD(arg0, s32 *, 0x1C4);
        M2C_FIELD(arg0, s32 *, 0xD8) = 0;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x28) = (s32) M2C_FIELD(arg0, s32 *, 0x34);
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) M2C_FIELD(arg0, s32 *, 0x44);
    M2C_FIELD(arg0, s32 *, 0xE8) = (s32) M2C_FIELD(arg0, s32 *, 0xF0);
    M2C_FIELD(arg0, s32 *, 0x170) = (s32) M2C_FIELD(arg0, s32 *, 0x1C8);
    M2C_FIELD(arg0, s32 *, 0x174) = (s32) M2C_FIELD(arg0, s32 *, 0x1CC);
    M2C_FIELD(arg0, s32 *, 0x184) = (s32) M2C_FIELD(arg0, s32 *, 0x1DC);
    M2C_FIELD(arg0, s32 *, 0x178) = (s32) M2C_FIELD(arg0, s32 *, 0x1D0);
    M2C_FIELD(arg0, s32 *, 0x188) = (s32) M2C_FIELD(arg0, s32 *, 0x1E0);
    M2C_FIELD(arg0, s32 *, 0x17C) = (s32) M2C_FIELD(arg0, s32 *, 0x1D4);
    M2C_FIELD(arg0, s32 *, 0x18C) = (s32) M2C_FIELD(arg0, s32 *, 0x1E4);
    M2C_FIELD(arg0, s32 *, 0x180) = (s32) M2C_FIELD(arg0, s32 *, 0x1D8);
    M2C_FIELD(arg0, s32 *, 0x190) = (s32) M2C_FIELD(arg0, s32 *, 0x1E8);
    M2C_FIELD(arg0, s32 *, 0xD8) = 1;
}
