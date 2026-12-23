/* lib/libs/nw4r_snd_snd_axvoice_5.c  0x801F833C-0x801F841C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 arg0);
void SetSrcType__Q44nw4r3snd6detail7AxVoiceFQ54nw4r3snd6detail7AxVoice7SrcTypef(void *arg0, s32 arg1, f32 farg0);
void SetVoiceSrcType__Q44nw4r3snd6detail17AxVoiceParamBlockFUl(void *arg0, s32 arg1);

/* 801F833C size 0xE0 exact match: wraps one AXVPB, object order, AX register writes */
void SetSrcType__Q44nw4r3snd6detail7AxVoiceFQ54nw4r3snd6detail7AxVoice7SrcTypef(void *arg0, s32 arg1, f32 farg0) {
    f32 temp_f1;
    s32 temp_r3;
    s32 var_r30;

    var_r30 = arg1;
    temp_r3 = OSDisableInterrupts();
    if ((s32) M2C_FIELD(arg0, s32 *, 0) == 0) {
        OSRestoreInterrupts(temp_r3);
        return;
    }
    if (var_r30 == 5) {
        temp_f1 = (farg0 * (f32) M2C_FIELD(arg0, s32 *, 0x18)) / 32000.0f;
        if (temp_f1 > 1.3333334f) {
            var_r30 = 2;
        } else if (temp_f1 > 1.0f) {
            var_r30 = 3;
        } else {
            var_r30 = 4;
        }
    }
    SetVoiceSrcType__Q44nw4r3snd6detail17AxVoiceParamBlockFUl(arg0, var_r30);
    OSRestoreInterrupts(temp_r3);
}
