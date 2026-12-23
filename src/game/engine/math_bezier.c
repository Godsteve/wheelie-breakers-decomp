/* game/engine/math_bezier.c  0x8001EF4C-0x8001EF90. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void Bezier_ctor(void);
void __dl__FPv(s32 arg0);
s32 dtor_8001EF50(s32 arg0, s32 arg1);

/* 8001EF4C size 0x4 proven: empty constructor */
void Bezier_ctor(void) {

}

/* 8001EF50 size 0x40 proven: deleting destructor */
s32 dtor_8001EF50(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
