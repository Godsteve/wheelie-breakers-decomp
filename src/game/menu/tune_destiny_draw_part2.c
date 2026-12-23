/* game/menu/tune_destiny_draw_part2.c  0x800DBC40-0x800DBCD8. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CCardInfoWindow_Draw(void *arg0);
void CCardThumb_Draw(CCardThumb *self);
void CDeckView_Draw(void *arg0);
void CDestinyDraw_Draw(void *arg0);
void CYesNoWindow_Draw(void *arg0);
void MenuData_Draw(void *arg0);
extern void *gCardInfoWindow;

/* 800DBC40 size 0x98 proven: state based draw */
void CDestinyDraw_Draw(void *arg0) {
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0);
    switch ((s32) temp_r0) {                        /* irregular */
    case 2:
        CDeckView_Draw(M2C_FIELD(arg0, void **, 8));
        break;
    case 3:
        CCardInfoWindow_Draw(gCardInfoWindow);
        break;
    case 4:
        CYesNoWindow_Draw(M2C_FIELD(arg0, void **, 0xC));
        CCardThumb_Draw(M2C_FIELD(arg0, CCardThumb **, 0x14));
        break;
    case 5:
        CYesNoWindow_Draw(M2C_FIELD(arg0, void **, 0xC));
        CCardThumb_Draw(M2C_FIELD(arg0, CCardThumb **, 0x14));
        break;
    }
    MenuData_Draw(M2C_FIELD(arg0, void **, 4));
}
