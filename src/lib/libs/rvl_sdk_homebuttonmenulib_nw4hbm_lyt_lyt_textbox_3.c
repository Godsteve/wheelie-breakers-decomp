/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_lyt_lyt_textbox_3.c  0x801D81E0-0x801D8220. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

extern struct TagProcessor;
void __dl__FPv(void *block);
struct TagProcessor *nw4hbm_ut_TagProcessorHelper_dtor(struct TagProcessor *self, s16 inCharge);

/* 801D81E0 size 0x40 guess: position in the library object order, behaviour and call structure */
/* Destructor of a small helper of the text writer; there is nothing to clean up. The memory is freed when inCharge
 * is above 0. Returns the object. */
struct TagProcessor *nw4hbm_ut_TagProcessorHelper_dtor(struct TagProcessor *self, s16 inCharge) {
    if (self != NULL && inCharge > 0) {
        __dl__FPv(self);
    }
    return self;
}
