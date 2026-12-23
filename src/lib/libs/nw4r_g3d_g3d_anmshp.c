/* lib/libs/nw4r_g3d_g3d_anmshp.c  0x8022B188-0x8022B224. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8022B188 size 0x3C likely: type string AnmObjShp, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Separates the shape change animation from its model. All links to the animation data are removed. */
extern "C" void nw4r_g3d_AnmObjShp_Release(AnmObjShp *self) {
    for (int i = 0; i < self->numBinding; i++) {
        self->binding[i] = BINDING_UNDEFINED;
    }
    self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, false);
}

#pragma cplusplus reset
#pragma pop

/* 8022B1C4 size 0x8 likely: type string AnmObjShp, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* only the node classes have children */
extern "C" AnmObjShpRes *nw4r_g3d_AnmObjShp_Attach(AnmObjShp *self, int index, AnmObjShpRes *res) {
    return NULL;
}

#pragma cplusplus reset
#pragma pop

/* 8022B1CC size 0x8 likely: type string AnmObjShp, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* This class has no children, so nothing is removed and NULL is returned. Classes with children replace this
 * function. */
extern "C" AnmObjShpRes *nw4r_g3d_AnmObjShp_Detach(AnmObjShp *self, int index) {
    return NULL;
}

#pragma cplusplus reset
#pragma pop

/* 8022B1D4 size 0x4 likely: type string AnmObjShp, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* only blending nodes have weights */
extern "C" void nw4r_g3d_AnmObjShp_SetWeight(AnmObjShp *self, int index, f32 weight) {
}

#pragma cplusplus reset
#pragma pop

/* 8022B1D8 size 0x8 likely: type string AnmObjShp, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* This class has no children to mix, so the weight is always 0. */
extern "C" f32 nw4r_g3d_AnmObjShp_GetWeight(const AnmObjShp *self, int index) {
    return 0.0f;
}

#pragma cplusplus reset
#pragma pop

/* 8022B1E0 size 0x4 likely: type string AnmObjShp, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Does nothing, because this class has no children. Classes with children replace this function. */
extern "C" void nw4r_g3d_AnmObjShp_DetachAll(AnmObjShp *self) {
}

#pragma cplusplus reset
#pragma pop

/* 8022B1E4 size 0x40 proven: type string AnmObjShp, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a shape change animation. */
extern "C" AnmObjShp *nw4r_g3d_AnmObjShp_dtor(AnmObjShp *self, s16 inCharge) {
    if (self != NULL) {
        AnmObj_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop
