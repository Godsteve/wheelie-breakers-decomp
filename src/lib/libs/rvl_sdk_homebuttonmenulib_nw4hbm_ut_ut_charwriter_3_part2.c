/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter_3_part2.c  0x801DC30C-0x801DC31C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

f32 GetFixedWidth__Q36nw4hbm2ut10CharWriterCFv(void *arg0);
u8 IsWidthFixed__Q36nw4hbm2ut10CharWriterCFv(void *arg0);

/* 801DC30C size 0x8 likely: position in the library object order, behaviour and call structure */
u8 IsWidthFixed__Q36nw4hbm2ut10CharWriterCFv(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x43);
}

/* 801DC314 size 0x8 likely: position in the library object order, behaviour and call structure */
f32 GetFixedWidth__Q36nw4hbm2ut10CharWriterCFv(void *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x44);
}
