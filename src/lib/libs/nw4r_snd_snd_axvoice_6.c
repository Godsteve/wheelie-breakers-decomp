/* lib/libs/nw4r_snd_snd_axvoice_6.c  0x801F8FDC-0x801F90B8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 arg0);
void SetVe__Q44nw4r3snd6detail7AxVoiceFff(void *arg0, f32 farg0, f32 farg1);

/* 801F8FDC size 0xDC exact match: wraps one AXVPB, object order, AX register writes */
void SetVe__Q44nw4r3snd6detail7AxVoiceFff(void *arg0, f32 farg0, f32 farg1) {
    s32 temp_r3;
    s32 temp_r3_2;

    temp_r3 = OSDisableInterrupts();
    if ((s32) M2C_FIELD(arg0, s32 *, 0) == 0) {
        OSRestoreInterrupts(temp_r3);
        return;
    }
    temp_r3_2 = OSDisableInterrupts();
    if ((s32) M2C_FIELD(arg0, s32 *, 0) == 0) {
        OSRestoreInterrupts(temp_r3_2);
    } else {
        if ((s32) M2C_FIELD(arg0, u8 *, 0xC) != 0) {
            M2C_FIELD(arg0, u8 *, 0xC) = 0U;
            M2C_FIELD(arg0, s16 *, 8) = (s16) (32767.0f * farg1);
        }
        M2C_FIELD(arg0, s16 *, 0xE) = (s16) (32767.0f * farg0);
        OSRestoreInterrupts(temp_r3_2);
    }
    OSRestoreInterrupts(temp_r3);
}
