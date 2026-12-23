/* lib/libs/nw4r_snd_snd_remotespeaker.c  0x80201608-0x80201688. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void OSCreateAlarm(void *arg0);
void OSSetAlarmUserData(void *arg0, s32 arg1);
void *__ct__Q34nw4r3snd13RemoteSpeakerFv(void *arg0);

/* 80201608 size 0x80 likely: WPAD speaker calls, WENC encode, object order */
void *__ct__Q34nw4r3snd13RemoteSpeakerFv(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 1) = 0;
    M2C_FIELD(arg0, s8 *, 2) = 0;
    M2C_FIELD(arg0, s8 *, 3) = 0;
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    OSCreateAlarm(arg0 + 0x40);
    OSSetAlarmUserData(arg0 + 0x40, (s32) arg0);
    OSCreateAlarm(arg0 + 0x70);
    OSSetAlarmUserData(arg0 + 0x70, (s32) arg0);
    return arg0;
}
