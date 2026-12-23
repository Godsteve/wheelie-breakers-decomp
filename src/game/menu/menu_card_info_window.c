/* game/menu/menu_card_info_window.c  0x800CF0C4-0x800CF150. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void *CCardInfoWindow_ctor(void *arg0);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);

/* 800CF0C4 size 0x8C tested: zeroes members of 0x2d4 singleton | live: off: fields keep 4C */
void *CCardInfoWindow_ctor(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x244) = 0;
    M2C_FIELD(arg0, s8 *, 0x245) = 0;
    M2C_FIELD(arg0, s32 *, 0x234) = 0;
    M2C_FIELD(arg0, s32 *, 0x238) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C0) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C4) = 0;
    M2C_FIELD(arg0, s32 *, 0x2D0) = 0;
    M2C_FIELD(arg0, s32 *, 0x248) = 0;
    M2C_FIELD(arg0, s32 *, 0x2A0) = 0;
    M2C_FIELD(arg0, s32 *, 0x240) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C8) = 0;
    M2C_FIELD(arg0, s8 *, 0x2CC) = 0;
    memset(arg0 + 0x24C, 0, 0x54);
    memset(arg0 + 0x2A4, 0, 0x10);
    M2C_FIELD(arg0, s32 *, 0x23C) = 0;
    return arg0;
}
