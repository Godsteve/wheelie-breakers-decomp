/* lib/sdk/rvl_wpad_wpad_3__80174100.c: WPADGetRadioSensitivity. Belongs to lib/sdk/rvl_wpad_wpad_3.c, kept apart because its declarations differ from its neighbours'. */
/* 80174100 size 0x44 proven: returns +0x983 */
#include "wb/sdk.h"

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
