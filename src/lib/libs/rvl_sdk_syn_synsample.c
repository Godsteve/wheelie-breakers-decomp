/* lib/libs/rvl_sdk_syn_synsample.c  0x801E2688-0x801E26C4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __HBMSYNSetupAdpcm__FP11HBMSYNVOICE(void *arg0);
void __HBMSYNSetupPcm16__FP11HBMSYNVOICE(void *arg0);
void __HBMSYNSetupPcm8__FP11HBMSYNVOICE(void *arg0);
void __HBMSYNSetupSample(void *arg0);

/* 801E2688 size 0x3C likely: position in the library object order, behaviour and call structure */
void __HBMSYNSetupSample(void *arg0) {
    u16 temp_r0;

    temp_r0 = *M2C_FIELD(arg0, u16 **, 0x18);
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        __HBMSYNSetupAdpcm__FP11HBMSYNVOICE(arg0);
        return;
    case 1:
        __HBMSYNSetupPcm16__FP11HBMSYNVOICE(arg0);
        return;
    case 2:
        __HBMSYNSetupPcm8__FP11HBMSYNVOICE(arg0);
        return;
    }
}
