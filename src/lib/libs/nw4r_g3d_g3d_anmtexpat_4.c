/* lib/libs/nw4r_g3d_g3d_anmtexpat_4.c  0x80227C04-0x80227D20. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 80227C04 size 0x30 proven: type string AnmObjTexPatOverride, vtable 802A3C50 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjTexPatOverride as text. */
extern "C" const char *nw4r_g3d_AnmObjTexPatOverride_GetTypeName(const AnmObjTexPatOverride *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 80227C34 size 0xC proven: type string AnmObjTexPatOverride, vtable 802A3C50 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjTexPatOverride. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjTexPatOverride_GetTypeObj(const AnmObjTexPatOverride *self) {
    return AnmObjTexPatOverride::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 80227C40 size 0x68 exact match: type string AnmObjTexPatOverride, vtable 802A3C50 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

extern "C" const void *const __vt__Q34nw4r3g3d16AnmObjTexPatNode[];

/* AnmObjTexPatNode::~AnmObjTexPatNode: from here on the object is a AnmObjTexPatNode again, then the children are released */
static inline void AnmObjTexPatNode_Destruct(AnmObjTexPatNode *self) {
    if (self != NULL) {
        *(const void *const **)self = __vt__Q34nw4r3g3d16AnmObjTexPatNode;
        self->DetachAll();
        AnmObjKind_Destruct(self);
    }
}

/* Destructor of a texture change animation that combines several children, where the last one wins. The
 * children are detached first, but not deleted. */
extern "C" AnmObjTexPatOverride *__dt__Q34nw4r3g3d20AnmObjTexPatOverrideFv(AnmObjTexPatOverride *self, s16 inCharge) {
    if (self != NULL) {
        AnmObjTexPatNode_Destruct(self);
    }
    return self;
}

#pragma cplusplus reset
#pragma pop

/* 80227CA8 size 0x30 proven: type string AnmObjTexPatNode, vtable 802A3C98 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class AnmObjTexPatNode as text. */
extern "C" const char *nw4r_g3d_AnmObjTexPatNode_GetTypeName(const AnmObjTexPatNode *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 80227CD8 size 0xC proven: type string AnmObjTexPatNode, vtable 802A3C98 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjTexPatNode. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjTexPatNode_GetTypeObj(const AnmObjTexPatNode *self) {
    return AnmObjTexPatNode::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop

/* 80227CE4 size 0x30 proven: type string AnmObjTexPat, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the name of the class as text. */
extern "C" const char *nw4r_g3d_AnmObjTexPat_GetTypeName(const AnmObjTexPat *self) {
    return self->GetTypeObj().GetTypeName();
}

#pragma cplusplus reset
#pragma pop

/* 80227D14 size 0xC proven: type string AnmObjTexPat, base-class vtable slot */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* Returns the type of this object, AnmObjTexPat. Used to check types while the program runs. */
extern "C" TypeObj nw4r_g3d_AnmObjTexPat_GetTypeObj(const AnmObjTexPat *self) {
    return AnmObjTexPat::GetTypeObjStatic();
}

#pragma cplusplus reset
#pragma pop
