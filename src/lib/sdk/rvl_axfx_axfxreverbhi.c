/* lib/sdk/rvl_axfx_axfxreverbhi.c  0x80145160-0x801451C4. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

s32 AXFXReverbHiExpInit(void *arg0);
void AXFXReverbHiInit(void *arg0);

/* 80145160 size 0x64 likely: maps the simple parameters to the Exp block */
void AXFXReverbHiInit(void *arg0) {
    f32 temp_f7;

    temp_f7 = M2C_FIELD(arg0, f32 *, 0x158);
    M2C_FIELD(arg0, s32 *, 0x110) = 5;
    M2C_FIELD(arg0, f32 *, 0x114) = temp_f7;
    M2C_FIELD(arg0, f32 *, 0x118) = temp_f7;
    M2C_FIELD(arg0, s32 *, 0x11C) = 0;
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(arg0, f32 *, 0x150);
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(arg0, f32 *, 0x148);
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) M2C_FIELD(arg0, f32 *, 0x154);
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) M2C_FIELD(arg0, f32 *, 0x15C);
    M2C_FIELD(arg0, f32 *, 0x130) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x134) = 1.0f;
    M2C_FIELD(arg0, s32 *, 0x138) = 0;
    M2C_FIELD(arg0, s32 *, 0x13C) = 0;
    M2C_FIELD(arg0, f32 *, 0x140) = (f32) M2C_FIELD(arg0, f32 *, 0x14C);
    M2C_FIELD(arg0, f32 *, 0x144) = 0.0f;
    AXFXReverbHiExpInit(arg0);
}
