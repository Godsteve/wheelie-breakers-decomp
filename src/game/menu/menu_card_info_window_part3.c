/* game/menu/menu_card_info_window_part3.c  0x800CFBF8-0x800CFC48. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CCardInfoWindow_Exec(void);
u32 CCardInfoWindow_WaitLoad();
s32 Pad_IsTrig(s32, s32, M2C_UNK);
extern void *gGameData;
extern s32 g_padManager;

/* 800CFBF8 size 0x50 tested: returns 0 when B (0x2000) pressed | live: =1: x no longer closes the window, =0: closes at once */
s32 CCardInfoWindow_Exec(void) {
    if ((CCardInfoWindow_WaitLoad() == 1U) && (Pad_IsTrig(g_padManager, M2C_FIELD(gGameData, s32 *, 0x7B38), 0x2000) != 0)) {
        return 0;
    }
    return 1;
}
