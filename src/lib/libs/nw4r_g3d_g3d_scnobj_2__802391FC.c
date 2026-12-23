/* lib/libs/nw4r_g3d_g3d_scnobj_2__802391FC.c: nw4r_g3d_ScnObj_SetBoundingVolume. Belongs to lib/libs/nw4r_g3d_g3d_scnobj_2.c, kept apart because its declarations differ from its neighbours'. */
/* 802391FC size 0x84 likely: RTTI type string ScnObj / ScnLeaf / ScnGroup, vtable slot */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off */
#pragma cplusplus on
#include "types.h"

namespace nw4r {
namespace math {

struct VEC3 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;

    VEC3() {}
    VEC3(const f32 *p) { x = p[0]; y = p[1]; z = p[2]; }
};
struct AABB { /* size 0x18 */
    /* 0x00 */ VEC3 min;
    /* 0x0C */ VEC3 max;
};

}
namespace g3d {

struct TypeObj {
    const void *name;
};

/* the fields and virtual functions of ScnObj that this function needs */
class ScnObj {
public:
    virtual bool IsDerivedFrom(TypeObj type) const;                     /* 0x08 */
    virtual void G3dProc(u32 task, u32 param, void *info);              /* 0x0C */
    virtual ~ScnObj();                                                  /* 0x10 */
    virtual const TypeObj GetTypeObj() const;                           /* 0x14 */
    virtual const char *GetTypeName() const;                            /* 0x18 */
    virtual int ForEach(int (*func)(ScnObj *obj, void *info), void *info, bool postOrder); /* 0x1C */
    virtual bool SetScnObjOption(u32 option, u32 value);                /* 0x20 */

    enum { OPTID_ENABLE_CULLING = 9 };
    enum BoundingVolumeType { BOUNDINGVOLUME_LOCAL, BOUNDINGVOLUME_WORLD, BOUNDINGVOLUME_MAX };

    /* 0x04 */ ScnObj *parent;
    /* 0x08 */ void *heap;
    /* 0x0C */ f32 mtx[3][3][4]; /* local, world, view */
    /* 0x9C */ math::AABB aabb[BOUNDINGVOLUME_MAX];
};

}
}

using namespace nw4r;
using namespace nw4r::g3d;

/* without a box the object is no longer tested against the view */
extern "C" bool nw4r_g3d_ScnObj_SetBoundingVolume(ScnObj *self, ScnObj::BoundingVolumeType type, const math::AABB *aabb) {
    if (aabb != NULL) {
        if (type < ScnObj::BOUNDINGVOLUME_MAX) {
            self->aabb[type] = *aabb;
            return self->SetScnObjOption(ScnObj::OPTID_ENABLE_CULLING, true);
        }
        return false;
    }
    return self->SetScnObjOption(ScnObj::OPTID_ENABLE_CULLING, false);
}

#pragma cplusplus reset
