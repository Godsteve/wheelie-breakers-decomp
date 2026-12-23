/* game/race1/race_debug_camera.c  0x80065880-0x800658C0. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 DebugCameraMove_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);

/* 80065880 size 0x40 likely: deletes itself; called by the debug menu destructor | live: not reached */
s32 DebugCameraMove_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
