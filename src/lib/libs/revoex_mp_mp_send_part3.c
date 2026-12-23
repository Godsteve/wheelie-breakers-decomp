/* lib/libs/revoex_mp_mp_send_part3.c  0x801F2638-0x801F265C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void MP_CleanupSendQueues(void);
extern s32 MP_Work;
void NETMemSet(s32 arg0, s32 arg1, s32 arg2);

/* 801F2638 size 0x24 guess: send queue handling, call structure */
void MP_CleanupSendQueues(void) {
    if ((s32) MP_Work != 0) {
        NETMemSet(MP_Work + 0xE3DC, 0, 0x200);
    }
}
