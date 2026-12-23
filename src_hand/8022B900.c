#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Handles messages from the scene: move on to the next frame, or note that the parent of this object has
 * changed. */
extern "C" void nw4r_g3d_AnmObjShpRes_G3dProc(AnmObjShpRes *self, u32 task, u32 param, void *info) {
    switch (task) {
    case G3DPROC_UPDATEFRAME:
        self->UpdateFrame();
        break;
    case G3DPROC_DETACH_PARENT:
        self->parent = NULL;
        break;
    case G3DPROC_ATTACH_PARENT:
        self->parent = (G3dObj *)info;
        break;
    }
}

#pragma cplusplus reset
