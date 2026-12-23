/* game/engine/system_pad_part5.c  0x8001B91C-0x8001BAD0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void Pad_GameDataCallback(s32 channel, s32 result);
s32 Pad_IsRepeat(s32, s32, s32);
s32 Pad_IsRepeatAny(s32 arg0, s32 arg1);
s32 Pad_ReadGameData(PadManager *self, s32 index, void *buffer, u16 size);
void Pad_SetEnabled(s32 arg0, s32 arg1, s8 arg2);
void Pad_StopMotor(Pad *self, s32 arg1);
void Pad_StopSpeaker(s32 arg0, s32 arg1);
void WPADControlMotor(s32 arg0, s32 arg1);
M2C_UNK WPADControlSpeaker(s32, M2C_UNK, M2C_UNK);
s32 WPADReadGameData(s32 channel, void *buffer, u16 size, u32 offset, void (*callback)(s32, s32));

/* 8001B91C size 0x80 proven: loop over four channels */
s32 Pad_IsRepeatAny(s32 arg0, s32 arg1) {
    s32 var_r31;

    var_r31 = 0;
loop_1:
    if (((s32) M2C_FIELD((arg0 + var_r31), u8 *, 0x270) != 0) && (Pad_IsRepeat(arg0, var_r31, arg1) != 0)) {
        return 1;
    }
    var_r31 += 1;
    if (var_r31 >= 4) {
        return 0;
    }
    goto loop_1;
}

/* 8001B99C size 0xC tested: writes byte 270[channel] | live: 0: held gas no longer accelerates (45.8 to 41.8), 1: accelerates again */
void Pad_SetEnabled(s32 arg0, s32 arg1, s8 arg2) {
    M2C_FIELD((arg0 + arg1), s8 *, 0x270) = arg2;
}

/* 8001B9A8 size 0x44 proven: WPADControlMotor(channel, 0) on Home menu open */
void Pad_StopMotor(Pad *self, s32 arg1) {
    s32 var_r5;

    var_r5 = 0;
    if ((arg1 >= 0) && (arg1 < 4) && ((s32) self[arg1].deviceState != 0xFD)) {
        var_r5 = 1;
    }
    if (var_r5 != 0) {
        WPADControlMotor(arg1, 0);
    }
}

/* 8001B9EC size 0x48 proven: WPADControlSpeaker(channel, 0) on Home menu open */
void Pad_StopSpeaker(s32 arg0, s32 arg1) {
    s32 var_r5;

    var_r5 = 0;
    if ((arg1 >= 0) && (arg1 < 4) && ((s32) M2C_FIELD((arg0 + (arg1 * 0x90)), s32 *, 4) != 0xFD)) {
        var_r5 = 1;
    }
    if (var_r5 != 0) {
        WPADControlSpeaker(arg1, 0, 0);
    }
}

/* 8001BA34 size 0x9C proven: WPADReadGameData into the caller's buffer */
/* Starts reading data that was stored inside a Wii Remote. Returns 0 when the read has started, otherwise an
 * error code. The callback stores the result when it is done. */
s32 Pad_ReadGameData(PadManager *self, s32 index, void *buffer, u16 size) {
    s32 result;

    self->gameDataError[index] = 1;
    /* State 2 = reading, 5 = finished. */
    self->gameDataState[index] = 2;
    self->gameDataRetry[index] = 0;
    self->gameDataResult[index] = 1;
    result = WPADReadGameData(index, buffer, size, 0, Pad_GameDataCallback);
    if (result != 0) {
        self->gameDataError[index] = result;
        self->gameDataState[index] = 5;
    }
    /* Kept for Pad_Update, which starts a failed read again. */
    self->gameDataBuffer[index] = buffer;
    self->gameDataSize[index] = size;
    return result;
}
