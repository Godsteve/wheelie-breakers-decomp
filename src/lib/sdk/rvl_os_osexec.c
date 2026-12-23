/* lib/sdk/rvl_os_osexec.c  0x80128D7C-0x80128D88. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

void OSExec_Callback(void);
extern s32 lbl_803B2118;

/* 80128D7C size 0xC guess: sets a done flag to 1 */
/* Marks the running request of OSExec as finished. */
void OSExec_Callback(void) {
    lbl_803B2118 = 1;
}
