s32 WPADSetDataFormat(s32, s32);
void KPADDisableDPD(s32);
void KPADEnableDPD(s32);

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
