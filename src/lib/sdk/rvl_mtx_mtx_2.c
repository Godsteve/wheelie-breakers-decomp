/* lib/sdk/rvl_mtx_mtx_2.c  0x8013322C-0x801332A8. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

void PSMTXRotRad(s32 arg0, s8 arg1, f32 farg0);
f32 PSMTXRotTrig(s32 arg0, s32 arg1, f64 farg0, f64 farg1);
f64 cos(f64 farg0);
f64 sin(f64 farg0);

/* 8013322C size 0x7C proven: sin and cos then PSMTXRotTrig */
void PSMTXRotRad(s32 arg0, s8 arg1, f32 farg0) {
    f32 temp_f31;

    temp_f31 = (f32) sin((f64) farg0);
    PSMTXRotTrig(arg0, (s32) arg1, (f64) temp_f31, (f64) (f32) cos((f64) farg0));
}
