/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_ut_ut_charwriter_3_part3.c  0x801DC458-0x801DC4A4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

f32 GetCursorX__Q36nw4hbm2ut10CharWriterCFv(void *arg0);
f32 GetCursorY__Q36nw4hbm2ut10CharWriterCFv(void *arg0);
void MoveCursorX__Q36nw4hbm2ut10CharWriterFf(void *arg0, f32 farg0);
void MoveCursorY__Q36nw4hbm2ut10CharWriterFf(void *arg0, f32 farg0);
void SetCursorX__Q36nw4hbm2ut10CharWriterFf(void *arg0, f32 farg0);
void SetCursorY__Q36nw4hbm2ut10CharWriterFf(void *arg0, f32 farg0);
void SetCursor__Q36nw4hbm2ut10CharWriterFff(void *arg0, f32 farg0, f32 farg1);

/* 801DC458 size 0xC likely: position in the library object order, behaviour and call structure */
void SetCursor__Q36nw4hbm2ut10CharWriterFff(void *arg0, f32 farg0, f32 farg1) {
    M2C_FIELD(arg0, f32 *, 0x2C) = farg0;
    M2C_FIELD(arg0, f32 *, 0x30) = farg1;
}

/* 801DC464 size 0x8 likely: position in the library object order, behaviour and call structure */
void SetCursorX__Q36nw4hbm2ut10CharWriterFf(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x2C) = farg0;
}

/* 801DC46C size 0x8 likely: position in the library object order, behaviour and call structure */
void SetCursorY__Q36nw4hbm2ut10CharWriterFf(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x30) = farg0;
}

/* 801DC474 size 0x10 likely: position in the library object order, behaviour and call structure */
void MoveCursorX__Q36nw4hbm2ut10CharWriterFf(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x2C) = (f32) (M2C_FIELD(arg0, f32 *, 0x2C) + farg0);
}

/* 801DC484 size 0x10 likely: position in the library object order, behaviour and call structure */
void MoveCursorY__Q36nw4hbm2ut10CharWriterFf(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x30) = (f32) (M2C_FIELD(arg0, f32 *, 0x30) + farg0);
}

/* 801DC494 size 0x8 likely: position in the library object order, behaviour and call structure */
f32 GetCursorX__Q36nw4hbm2ut10CharWriterCFv(void *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x2C);
}

/* 801DC49C size 0x8 likely: position in the library object order, behaviour and call structure */
f32 GetCursorY__Q36nw4hbm2ut10CharWriterCFv(void *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x30);
}
