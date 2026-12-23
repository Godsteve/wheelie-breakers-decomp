/* lib/libs/nw4r_g3d_g3d_anmvis.c  0x80224890-0x8022496C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void G3dProc__Q34nw4r3g3d9AnmObjVisFUlUlPv(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void SetAnmFlag__Q34nw4r3g3d6AnmObjFQ44nw4r3g3d6AnmObj7AnmFlagb(void *arg0, s32 arg1, s32 arg2);
s32 nw4r_g3d_AnmObjVis_Attach(void);
s32 nw4r_g3d_AnmObjVis_Detach(void);

/* 80224890 size 0x3C likely: type string AnmObjVis, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Separates the visibility animation from its model. All nodes lose their link to the animation data. */
extern "C" void nw4r_g3d_AnmObjVis_Release(AnmObjVis *self) {
    for (int i = 0; i < self->numBinding; i++) {
        self->binding[i] = BINDING_UNDEFINED;
    }
    self->SetAnmFlag(AnmObj::FLAG_ANM_BOUND, false);
}

#pragma cplusplus reset
#pragma pop

/* 802248CC size 0x8 likely: type string AnmObjVis, base-class vtable slot */
s32 nw4r_g3d_AnmObjVis_Attach(void) {
    return 0;
}

/* 802248D4 size 0x8 likely: type string AnmObjVis, base-class vtable slot */
s32 nw4r_g3d_AnmObjVis_Detach(void) {
    return 0;
}

/* 802248DC size 0x50 exact match: base-class vtable slot 1 */
void G3dProc__Q34nw4r3g3d9AnmObjVisFUlUlPv(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg1) {                                 /* irregular */
    case 0x8:
        SetAnmFlag__Q34nw4r3g3d6AnmObjFQ44nw4r3g3d6AnmObj7AnmFlagb(arg0, 2, 1);
        return;
    case 0x10003:
        M2C_FIELD(arg0, s32 *, 4) = 0;
        return;
    case 0x10002:
        M2C_FIELD(arg0, s32 *, 4) = arg3;
        return;
    }
}

/* 8022492C size 0x40 proven: type string AnmObjVis, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Destructor of a visibility animation. */
extern "C" AnmObjVis *nw4r_g3d_AnmObjVis_dtor(AnmObjVis *self, s16 inCharge) {
    if (self != NULL) {
        AnmObj_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop
