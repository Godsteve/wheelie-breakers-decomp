/* lib/libs/revoex_mp_mp_thread.c  0x801F3C9C-0x801F3CF4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void MP_ClearThreads(void);
extern s32 MP_Work;
M2C_UNK memset(s32, M2C_UNK, M2C_UNK);

/* 801F3C9C size 0x58 likely: thread entry / control, call structure */
void MP_ClearThreads(void) {
    s32 temp_r31;

    temp_r31 = MP_Work;
    if (temp_r31 != 0) {
        memset(temp_r31 + 0xDB74, 0, 0x80);
        memset(temp_r31 + 0xDC14, 0, 4);
    }
}
