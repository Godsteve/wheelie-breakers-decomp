/* lib/libs/revoex_mp_mp_part3.c  0x801F1B24-0x801F1B80. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void MP_FreeSendBuffer(s32 arg0);
extern s32 MP_Work;
void MPiWaitForResponse(s32 arg0, s32 arg1);
void OSInitSemaphore(s32 *arg0, s32 arg1);
s32 OSSendMessage(void *arg0, s32 arg1, s32 arg2);
s32 OSWaitSemaphore(s32 *arg0);

/* 801F1B24 size 0x18 likely: local wireless multi-play layer over WD, call structure */
void MP_FreeSendBuffer(s32 arg0) {
    OSSendMessage(MP_Work + 0xCDA0, arg0, 0);
}

/* 801F1B3C size 0x44 guess: local wireless multi-play layer over WD, call structure */
void MPiWaitForResponse(s32 arg0, s32 arg1) {
    if (arg1 == 1) {
        OSInitSemaphore(arg0 + 0x2C, 0);
        OSWaitSemaphore(arg0 + 0x2C);
    }
}
