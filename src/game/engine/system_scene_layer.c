/* game/engine/system_scene_layer.c  0x8001BD6C-0x8001BDFC. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

M2C_UNK Mtx34_ctor(s32);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
s32 SceneLayer_ctor(s32 arg0);
s32 SceneLayer_dtor(SceneLayer *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8001BD6C size 0x34 proven: constructs matrices at 80 and B0 */
s32 SceneLayer_ctor(s32 arg0) {
    Mtx34_ctor(arg0 + 0x80);
    return arg0;
}

/* 8001BDA0 size 0x5C proven: frees object array */
s32 SceneLayer_dtor(SceneLayer *self, s32 arg1) {
    if (self != NULL) {
        Mtx34_dtor((s32) &self->viewMtx, -1);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}
