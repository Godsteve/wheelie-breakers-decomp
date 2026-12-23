/* lib/sdk/rvl_axfx_axfxreverbhi_2.c  0x801451E8-0x801451EC. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

void AXFXReverbHiCallback(void);
M2C_UNK AXFXReverbHiExpCallback();

/* 801451E8 size 0x4 proven: tail call to the Exp callback */
void AXFXReverbHiCallback(void) {
    AXFXReverbHiExpCallback();
}
