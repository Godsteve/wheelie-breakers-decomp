/* game/menu/tune_destiny_draw_task_part3.c  0x800DC01C-0x800DC044. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CDestinyDrawTask_Draw(void *arg0);
void CDestinyDraw_Draw(void *arg0);

/* 800DC01C size 0x28 proven: vtable slot +68 of RTTI class CDestinyDrawTask */
s32 CDestinyDrawTask_Draw(void *arg0) {
    CDestinyDraw_Draw(M2C_FIELD(arg0, void **, 0x18));
    return 0;
}
