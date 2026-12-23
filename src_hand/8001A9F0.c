void Pad_ExtensionCallback(s32 channel, s32 type);
void WPADSetExtensionCallback(s32 channel, void (*callback)(s32, s32));
void WPADSetDataFormat(s32 channel, s32 format);
void KPADEnableDPD(s32 channel);
void KPADDisableDPD(s32 channel);
void *memset(void *dst, s32 value, u32 size);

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
