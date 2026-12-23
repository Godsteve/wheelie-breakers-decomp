/* wb-flags: -ipa file -inline auto,level=3 */

extern WPADControlBlock *_wpdcb[];      /* one per Wii Remote */

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 enabled);

/* Returns how well the radio signal of a controller is received. */
u8 WPADGetRadioSensitivity(s32 chan) {
    WPADControlBlock *work = _wpdcb[chan];
    s32 enabled = OSDisableInterrupts();
    u8 sensitivity = work->radioSensitivity;

    OSRestoreInterrupts(enabled);
    return sensitivity;
}
