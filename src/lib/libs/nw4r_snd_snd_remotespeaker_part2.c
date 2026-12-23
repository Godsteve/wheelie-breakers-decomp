/* lib/libs/nw4r_snd_snd_remotespeaker_part2.c  0x80201CF4-0x80201F0C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void ContinueAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext(s32 arg0);
s32 *GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(void);
s32 GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(s32 arg0, s32 arg1);
s32 OSDisableInterrupts(void);
s32 OSGetAlarmUserData(void *arg0);
s32 OSRestoreInterrupts(s32 arg0);
void SpeakerOffCallback__Q34nw4r3snd13RemoteSpeakerFll(s32 arg0, s32 arg1);
void SpeakerPlayCallback__Q34nw4r3snd13RemoteSpeakerFll(s32 arg0, s32 arg1);

/* 80201CF4 size 0xE8 likely: WPAD speaker calls, WENC encode, object order */
void SpeakerPlayCallback__Q34nw4r3snd13RemoteSpeakerFll(s32 arg0, s32 arg1) {
    M2C_UNK (*temp_r12)(s32, s32);
    s32 temp_r3;

    temp_r3 = GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(), arg0);
    switch (arg1) {                                 /* irregular */
    case 0:
        M2C_FIELD(temp_r3, s32 *, 8) = 4;
        break;
    case -2:
        M2C_FIELD(temp_r3, s32 *, 0x10) = 2;
        break;
    case -3:
        M2C_FIELD(temp_r3, s32 *, 8) = 0;
        break;
    case -1:
        M2C_FIELD(temp_r3, s32 *, 8) = 0;
        break;
    default:
        M2C_FIELD(temp_r3, s32 *, 8) = 0;
        break;
    }
    if ((arg1 != -2) && ((s32) M2C_FIELD(temp_r3, u8 *, 4) != 0)) {
        temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(s32, s32), 0x38);
        if (temp_r12 != NULL) {
            temp_r12(arg0, arg1);
            M2C_FIELD(temp_r3, M2C_UNK (**)(s32, s32), 0x38) = NULL;
        }
    }
    M2C_FIELD(temp_r3, s8 *, 5) = 0;
}

/* 80201DDC size 0xE8 likely: WPAD speaker calls, WENC encode, object order */
void SpeakerOffCallback__Q34nw4r3snd13RemoteSpeakerFll(s32 arg0, s32 arg1) {
    M2C_UNK (*temp_r12)(s32, s32);
    s32 temp_r3;

    temp_r3 = GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(), arg0);
    switch (arg1) {                                 /* irregular */
    case 0:
        M2C_FIELD(temp_r3, s32 *, 8) = 6;
        break;
    case -2:
        M2C_FIELD(temp_r3, s32 *, 0x10) = 3;
        break;
    case -3:
        M2C_FIELD(temp_r3, s32 *, 8) = 0;
        break;
    case -1:
        M2C_FIELD(temp_r3, s32 *, 8) = 0;
        break;
    default:
        M2C_FIELD(temp_r3, s32 *, 8) = 0;
        break;
    }
    if ((arg1 != -2) && ((s32) M2C_FIELD(temp_r3, u8 *, 4) != 0)) {
        temp_r12 = M2C_FIELD(temp_r3, M2C_UNK (**)(s32, s32), 0x38);
        if (temp_r12 != NULL) {
            temp_r12(arg0, arg1);
            M2C_FIELD(temp_r3, M2C_UNK (**)(s32, s32), 0x38) = NULL;
        }
    }
    M2C_FIELD(temp_r3, s8 *, 5) = 0;
}

/* 80201EC4 size 0x48 likely: WPAD speaker calls, WENC encode, object order */
void ContinueAlarmHandler__Q34nw4r3snd13RemoteSpeakerFP7OSAlarmP9OSContext(s32 arg0) {
    s32 temp_r31;

    temp_r31 = OSDisableInterrupts();
    OSGetAlarmUserData((void *) arg0);
    OSRestoreInterrupts(temp_r31);
}
