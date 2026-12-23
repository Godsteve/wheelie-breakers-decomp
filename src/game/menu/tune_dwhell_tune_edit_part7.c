/* game/menu/tune_dwhell_tune_edit_part7.c  0x800CEF48-0x800CEF5C. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

s32 CDwhellTuneView_IsSetEffectActive(void *arg0);

/* 800CEF48 size 0x14 tested: returns flag b8 != 0 | live: 1 during the scan effect, 0 afterwards; =1: screen waits for ever */
s32 CDwhellTuneView_IsSetEffectActive(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0xB8) != 0;
}
