/* game/engine/system_pad_part2.c  0x8001A9F0-0x8001ACC0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void KPADDisableDPD(s32 channel);
void KPADEnableDPD(s32 channel);
void Pad_ExtensionCallback(s32 channel, s32 type);
s32 Pad_HasClassic(Pad *self, s32 arg1);
s32 Pad_HasExtension(Pad *self, s32 arg1);
s32 Pad_HasNunchuk(Pad *self, s32 arg1);
s32 Pad_IsConnected(Pad *self, s32 arg1);
s32 Pad_IsJustConnected(Pad *self, s32 arg1);
void Pad_OnConnect(PadManager *self, s32 index, s32 result);
void Pad_SetDataMode(void *self, u32 mode);
void WPADSetDataFormat(s32 channel, s32 format);
void WPADSetExtensionCallback(s32 channel, void (*callback)(s32, s32));
void *memset(void *dst, s32 value, u32 size);

/* 8001A9F0 size 0xE0 proven: stores connection result */
/* Called when a pad connects or is lost. result: 0 connected, -1 no pad, -2 is ignored. */
void Pad_OnConnect(PadManager *self, s32 index, s32 result) {
    if (index >= 0 && index < 4) {
        switch (result) {
        case 0:
            self->pads[index].deviceState = 0;
            /* Connected: watch the extension port and set the data format. */
            WPADSetExtensionCallback(index, Pad_ExtensionCallback);
            WPADSetDataFormat(index, self->motionMode);
            if ((u32)self->motionMode == 2) {
                KPADEnableDPD(index);
            } else {
                KPADDisableDPD(index);
            }
            /* Runs from 120 frames after a new connection. */
            self->pads[index].connectTimer = 120;
            break;
        case -2:
            break;
        case -1:
            self->pads[index].deviceState = 0xFD;
            /* Lost: clear all button and motion values. */
            memset(&self->pads[index].hold, 0, 0x84);
            break;
        }
    }
}

/* 8001AAD0 size 0xE4 likely: chooses the WPAD data format from device and motion mode | live: ran only where expected */
#define WPADSetDataFormat ((s32 (*)(s32, s32))WPADSetDataFormat)
#define KPADDisableDPD ((void (*)(s32))KPADDisableDPD)
#define KPADEnableDPD ((void (*)(s32))KPADEnableDPD)
/* Changes which data all four remotes send: mode 0 buttons, 1 with motion, 2 with motion and pointer. Nothing
 * happens when the mode is already set or is larger than 2. */
void Pad_SetDataMode(void *self, u32 mode) {
    void *pad;
    s32 padNo;
    s32 known;
    s32 device;

    if (mode <= 2U) {
        if ((u32) M2C_FIELD(self, u32 *, 0x26C) != mode) {
            pad = self;
            padNo = 0;
            do {
                device = M2C_FIELD(pad, s32 *, 4);
                known = 1;
                /* The format number depends on the device: remote alone, Nunchuk (+3) or Classic Controller (+6). */
                switch (device) {                  /* irregular */
                case 0xFB:
                case 0x0:
                    WPADSetDataFormat(padNo, mode);
                    break;
                case 0x1:
                    WPADSetDataFormat(padNo, mode + 3);
                    break;
                case 0x2:
                    WPADSetDataFormat(padNo, mode + 6);
                    break;
                default:
                    known = 0;
                    break;
                }
                if (known != 0) {
                    /* Switches a KPAD flag, probably for the pointer. */
                    if (mode == 2U) {
                        KPADEnableDPD(padNo);
                    } else {
                        KPADDisableDPD(padNo);
                    }
                }
                padNo += 1;
                pad += 0x90;
            } while (padNo < 4);
        }
        /* +0x26C is motionMode. */
        M2C_FIELD(self, u32 *, 0x26C) = mode;
    }
}
#undef WPADSetDataFormat
#undef KPADDisableDPD
#undef KPADEnableDPD

/* 8001ABB4 size 0x34 proven: device state not 0xFD */
s32 Pad_IsConnected(Pad *self, s32 arg1) {
    s32 var_r5;

    var_r5 = 0;
    if ((arg1 >= 0) && (arg1 < 4) && ((s32) self[arg1].deviceState != 0xFD)) {
        var_r5 = 1;
    }
    return var_r5;
}

/* 8001ABE8 size 0x34 proven: device state 1 */
s32 Pad_HasNunchuk(Pad *self, s32 arg1) {
    s32 var_r5;

    var_r5 = 0;
    if ((arg1 >= 0) && (arg1 < 4) && ((s32) self[arg1].deviceState == 1)) {
        var_r5 = 1;
    }
    return var_r5;
}

/* 8001AC1C size 0x34 proven: device state 2 */
s32 Pad_HasClassic(Pad *self, s32 arg1) {
    s32 var_r5;

    var_r5 = 0;
    if ((arg1 >= 0) && (arg1 < 4) && ((s32) self[arg1].deviceState == 2)) {
        var_r5 = 1;
    }
    return var_r5;
}

/* 8001AC50 size 0x3C likely: true for states other than 0 and 0xFF | live: ran only where expected */
s32 Pad_HasExtension(Pad *self, s32 arg1) {
    s32 temp_r0;
    s32 var_r5;

    var_r5 = 1;
    if ((arg1 >= 0) && (arg1 < 4) && ((temp_r0 = self[arg1].deviceState, ((temp_r0 == 0) != 0)) || (temp_r0 == 0xFF))) {
        var_r5 = 0;
    }
    return var_r5;
}

/* 8001AC8C size 0x34 tested: tests the connect timer | live: 0, and 1 after the connect timer of that pad was set to 60 */
s32 Pad_IsJustConnected(Pad *self, s32 arg1) {
    s32 var_r5;

    var_r5 = 0;
    if ((arg1 >= 0) && (arg1 < 4) && ((s32) self[arg1].connectTimer > 0)) {
        var_r5 = 1;
    }
    return var_r5;
}
