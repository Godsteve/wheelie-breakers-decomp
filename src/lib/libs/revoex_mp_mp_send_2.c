/* lib/libs/revoex_mp_mp_send_2.c  0x801F4BE0-0x801F4BF8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void MP_FinishSendRequest(s32 arg0, void *arg1);
void MPiNotifyDataSentToPort(s32 arg0, void *arg1);

/* 801F4BE0 size 0x18 likely: stores the result and calls MP_FinishSendRequest */
void MPiNotifyDataSentToPort(s32 arg0, void *arg1) {
    s32 *temp_r5;

    temp_r5 = M2C_FIELD(arg1, s32 **, 0x20);
    if (temp_r5 != NULL) {
        *temp_r5 = M2C_FIELD(arg1, s32 *, 0x1C);
    }
    MP_FinishSendRequest(arg0, arg1);
}
