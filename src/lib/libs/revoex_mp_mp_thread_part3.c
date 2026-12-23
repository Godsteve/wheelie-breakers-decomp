/* lib/libs/revoex_mp_mp_thread_part3.c  0x801F46A4-0x801F470C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 MP_InitNotifyThread(void);
void MP_PollAlarmPost(void);
extern s32 MP_Work;
s32 OSSendMessage(void *arg0, s32 arg1, s32 arg2);
M2C_UNK memset(s32, M2C_UNK, M2C_UNK);

/* 801F46A4 size 0x18 guess: posts to the queue at +0xDBF4 */
void MP_PollAlarmPost(void) {
    OSSendMessage(MP_Work + 0xDBF4, 0, 0);
}

/* 801F46BC size 0x50 likely: thread entry / control, call structure */
s32 MP_InitNotifyThread(void) {
    s32 temp_r31;

    temp_r31 = MP_Work;
    memset(temp_r31 + 0x61C0, 0, 0x2000);
    memset(temp_r31 + 0xE5F0, 0, 0x318);
    return 0;
}
