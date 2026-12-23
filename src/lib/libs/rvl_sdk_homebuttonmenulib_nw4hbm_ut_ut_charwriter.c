/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter.c  0x801DB1C4-0x801DB214. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 GetFont__Q36nw4hbm2ut10CharWriterCFv(void *arg0);
void SetFont__Q36nw4hbm2ut10CharWriterFRCQ36nw4hbm2ut4Font(void *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 __dt__Q36nw4hbm2ut10CharWriterFv(s32 arg0, s32 arg1);

/* 801DB1C4 size 0x40 likely: position in the library object order, behaviour and call structure */
s32 __dt__Q36nw4hbm2ut10CharWriterFv(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 801DB204 size 0x8 likely: position in the library object order, behaviour and call structure */
void SetFont__Q36nw4hbm2ut10CharWriterFRCQ36nw4hbm2ut4Font(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x48) = arg1;
}

/* 801DB20C size 0x8 likely: position in the library object order, behaviour and call structure */
s32 GetFont__Q36nw4hbm2ut10CharWriterCFv(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x48);
}
