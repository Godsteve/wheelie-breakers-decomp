/* lib/sdk/runtime_gecko_exceptionppc.c  0x801501A8-0x801501E8. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"

void __dl__FPv(s32 arg0);
s32 __dt__bad_exception(s32 arg0, s32 arg1);

/* 801501A8 size 0x40 likely: deletes itself, next to bad_exception */
s32 __dt__bad_exception(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
