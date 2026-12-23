/* lib/libs/nw4r_snd_snd_axvoice_2.c  0x801F7A3C-0x801F7AD4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 IsDataAddressCoverd__Q44nw4r3snd6detail7AxVoiceCFPCvPCv(void *voice, u32 start, u32 end);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 arg0);

/* 801F7A3C size 0x98 exact match: wraps one AXVPB, object order, AX register writes */
/* Tells whether the sound data of this voice begins in the memory range from start to end. Used before memory
 * with sound data is given free. "Coverd" is the spelling of the library. */
s32 IsDataAddressCoverd__Q44nw4r3snd6detail7AxVoiceCFPCvPCv(void *voice, u32 start, u32 end) {
    s32 interrupts;
    s32 waveData;
    s32 inRange;
    s32 covered;

    interrupts = OSDisableInterrupts();
    /* 0x00: DSP voice; without one nothing is played */
    if ((s32) M2C_FIELD(voice, s32 *, 0) == 0) {
        OSRestoreInterrupts(interrupts);
        return 0;
    }
    /* 0x10: address of the sound data */
    waveData = M2C_FIELD(voice, s32 *, 0x10);
    covered = 0;
    if (waveData != 0) {
        inRange = ((start <= (u32) waveData) && ((u32) waveData <= end)) ? 1 : 0;
        if (inRange != 0) {
            covered = 1;
        }
    }
    OSRestoreInterrupts(interrupts);
    return covered;
}
