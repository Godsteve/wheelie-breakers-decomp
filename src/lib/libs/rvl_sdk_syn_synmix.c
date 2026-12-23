/* lib/libs/rvl_sdk_syn_synmix.c  0x801E1EF4-0x801E1FE4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void HBMMIXSetAuxA(void *arg0, s32 arg1);
void HBMMIXSetFader(void *arg0, s32 arg1);
void HBMMIXSetInput(void *arg0, s32 arg1);
void HBMMIXSetPan(void *arg0, s32 arg1);
s32 __HBMSYNGetVoiceFader(void *arg0);
s32 __HBMSYNGetVoiceInput(void *arg0);
void __HBMSYNSetupPan(void *arg0);
void __HBMSYNUpdateMix(void *arg0);

/* 801E1EF4 size 0x18 likely: position in the library object order, behaviour and call structure */
void __HBMSYNSetupPan(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0xF) = (u8) M2C_FIELD((M2C_FIELD(arg0, s32 *, 8) + M2C_FIELD(arg0, u8 *, 0xC)), u8 *, 0xEC);
}

/* 801E1F0C size 0x14 likely: position in the library object order, behaviour and call structure */
s32 __HBMSYNGetVoiceInput(void *arg0) {
    return (s32) (M2C_FIELD(arg0, s32 *, 0x2C) + M2C_FIELD(arg0, s32 *, 0x34)) >> 0x10;
}

/* 801E1F20 size 0x24 likely: position in the library object order, behaviour and call structure */
s32 __HBMSYNGetVoiceFader(void *arg0) {
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 8);
    return (s32) (M2C_FIELD(temp_r4, s32 *, 0x68) + M2C_FIELD((temp_r4 + (M2C_FIELD(arg0, u8 *, 0xC) * 4)), s32 *, 0x6C)) >> 0x10;
}

/* 801E1F44 size 0xA0 likely: position in the library object order, behaviour and call structure */
void __HBMSYNUpdateMix(void *arg0) {
    void *temp_r5;

    HBMMIXSetInput(M2C_FIELD(arg0, void **, 4), (s32) (M2C_FIELD(arg0, s32 *, 0x2C) + M2C_FIELD(arg0, s32 *, 0x34)) >> 0x10);
    HBMMIXSetAuxA(M2C_FIELD(arg0, void **, 4), (s32) M2C_FIELD((M2C_FIELD(arg0, void **, 8) + (M2C_FIELD(arg0, u8 *, 0xC) * 4)), s32 *, 0xAC) >> 0x10);
    temp_r5 = M2C_FIELD(arg0, void **, 8);
    HBMMIXSetFader(M2C_FIELD(arg0, void **, 4), (s32) (M2C_FIELD(temp_r5, s32 *, 0x68) + M2C_FIELD((temp_r5 + (M2C_FIELD(arg0, u8 *, 0xC) * 4)), s32 *, 0x6C)) >> 0x10);
    HBMMIXSetPan(M2C_FIELD(arg0, void **, 4), (s32) M2C_FIELD((M2C_FIELD(arg0, void **, 8) + M2C_FIELD(arg0, u8 *, 0xC)), u8 *, 0xEC));
}
