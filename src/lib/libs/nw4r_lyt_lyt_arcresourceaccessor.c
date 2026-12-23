/* lib/libs/nw4r_lyt_lyt_arcresourceaccessor.c  0x801C79D0-0x801C7A3C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
s32 __dt__Q34nw4r3lyt16ResourceAccessorFv(s32 arg0, s32 arg1);
s32 __dt__Q36nw4hbm3lyt19ArcResourceAccessorFv(s32 arg0, s32 arg1);
void *__dt__Q46nw4hbm2ut6detail12LinkListImplFv(void *arg0, s32 arg1);

/* 801C79D0 size 0x6C exact match: position in the library object order, behaviour and call structure */
s32 __dt__Q36nw4hbm3lyt19ArcResourceAccessorFv(s32 arg0, s32 arg1) {
    void *temp_r3;

    if (arg0 != 0) {
        temp_r3 = arg0 + 0x24;
        if (temp_r3 != NULL) {
            __dt__Q46nw4hbm2ut6detail12LinkListImplFv(temp_r3, 0);
        }
        __dt__Q34nw4r3lyt16ResourceAccessorFv(arg0, 0);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
