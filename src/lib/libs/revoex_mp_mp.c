/* lib/libs/revoex_mp_mp.c  0x801F1794-0x801F17D0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 MPiUnlockWirelessDriver(void);
extern s32 MPi_ncdLockId;
s32 NCDUnlockWirelessDriver(s32 arg0);
s32 NWC24ResumeScheduler(void);

/* 801F1794 size 0x3C likely: calls NCDUnlockWirelessDriver */
s32 MPiUnlockWirelessDriver(void) {
    s32 temp_r3;

    temp_r3 = MPi_ncdLockId;
    if (temp_r3 >= 0) {
        MPi_ncdLockId = -1;
        NCDUnlockWirelessDriver(temp_r3);
    }
    NWC24ResumeScheduler();
    return 0;
}
