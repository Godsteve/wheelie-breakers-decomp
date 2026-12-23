/* game/engine/system_scene_layer_part3.c  0x8001C7C8-0x8001C808. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void __dl__FPv(s32 arg0);
s32 dtor_8001C7C8(s32 arg0, s32 arg1);

/* 8001C7C8 size 0x40 guess: trivial inline destructor in this file | live: not reached */
s32 dtor_8001C7C8(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}
