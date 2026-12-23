/* lib/libs/nw4r_g3d_g3d_xsi__80238018.c: nw4r_g3d_CalcWorldMtx_Xsi. Belongs to lib/libs/nw4r_g3d_g3d_xsi.c, kept apart because its declarations differ from its neighbours'. */
/* 80238018 size 0x1B4 likely: object order, TexSrt function table */
#include "wb/libs.h"

/* wb-flags: -inline auto -ipa file -fp_contract off -Cpp_exceptions off */
#pragma cplusplus on
#include "types.h"

namespace nw4r {
namespace math {
struct _VEC3 {
    f32 x, y, z;
};
struct VEC3 : _VEC3 {
    VEC3() {}
    VEC3(f32 fx, f32 fy, f32 fz) {
        x = fx;
        y = fy;
        z = fz;
    }
};
struct MTX34 {
    f32 _00, _01, _02, _03;
    f32 _10, _11, _12, _13;
    f32 _20, _21, _22, _23;
};
} // namespace math

namespace g3d {
/* the local transform of a node for one frame of its animation */
struct ChrAnmResult { /* size 0x4C */
    enum Flag {
        FLAG_MTX_IDENT = 1 << 1,
        FLAG_ROT_TRANS_ZERO = 1 << 2,
        FLAG_SCALE_ONE = 1 << 3,
        FLAG_SCALE_UNIFORM = 1 << 4,
        FLAG_ROT_ZERO = 1 << 5
    };

    /* 0x00 */ u32 flags;
    /* 0x04 */ math::VEC3 s;
    /* 0x10 */ math::VEC3 rawR;
    /* 0x1C */ math::MTX34 rt;
};

/* what is known about the scale of a world matrix */
struct WorldMtxAttr {
    enum Attr {
        ATTR_S_UNIFORM = 1 << 28,
        ATTR_ALL_S_UNIFORM = 1 << 29,
        ATTR_S_ONE = 1 << 30,
        ATTR_ALL_S_ONE = 1 << 31
    };

    static u32 AnmScaleUniform(u32 attr) { return attr | ATTR_S_UNIFORM; }
    static u32 AnmNotScaleUniform(u32 attr) { return attr & ~(ATTR_S_UNIFORM | ATTR_ALL_S_UNIFORM | ATTR_S_ONE | ATTR_ALL_S_ONE); }
    static bool IsScaleOne(u32 attr) { return (attr & ATTR_S_ONE) ? true : false; }
    static u32 AnmScaleOne(u32 attr) { return attr | ATTR_S_ONE; }
    static u32 AnmNotScaleOne(u32 attr) { return attr & ~(ATTR_S_ONE | ATTR_ALL_S_ONE); }
    static bool IsAllScaleOne(u32 attr) { return (attr & ATTR_ALL_S_ONE) ? true : false; }
};
} // namespace g3d
} // namespace nw4r
using namespace nw4r;
using namespace nw4r::g3d;

extern "C" {
void PSMTXCopy(const math::MTX34* in, math::MTX34* out);
void PSMTXConcat(const math::MTX34* a, const math::MTX34* b, math::MTX34* out);
math::MTX34* MTX34Trans__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3(math::MTX34* out, const math::MTX34* in, const math::VEC3* trans);
}

namespace nw4r {
namespace math {
inline MTX34* MTX34Copy(MTX34* out, const MTX34* in) {
    PSMTXCopy(in, out);
    return out;
}
inline MTX34* MTX34Mult(MTX34* out, const MTX34* a, const MTX34* b) {
    PSMTXConcat(a, b, out);
    return out;
}
inline MTX34* MTX34Trans(MTX34* out, const MTX34* in, const VEC3* trans) {
    return MTX34Trans__Q24nw4r4mathFPQ34nw4r4math5MTX34PCQ34nw4r4math5MTX34PCQ34nw4r4math4VEC3(out, in, trans);
}
} // namespace math
} // namespace nw4r

/* Softimage: the scale of the parent is handed on and multiplied (hierarchical scaling) */
extern "C" u32 nw4r_g3d_CalcWorldMtx_Xsi(math::MTX34* world, math::VEC3* scale, const math::MTX34* parent, const math::VEC3* parentScale, u32 attr, const ChrAnmResult* result) {
    u32 flag = result->flags;
    u32 newAttr = attr;

    if ((flag & ChrAnmResult::FLAG_MTX_IDENT) || (flag & ChrAnmResult::FLAG_ROT_TRANS_ZERO)) {
        math::MTX34Copy(world, parent);
    } else if (flag & ChrAnmResult::FLAG_ROT_ZERO) {
        if (WorldMtxAttr::IsAllScaleOne(attr)) {
            math::VEC3 trans(result->rt._03, result->rt._13, result->rt._23);
            math::MTX34Trans(world, parent, &trans);
        } else {
            math::VEC3 trans(parentScale->x * result->rt._03, parentScale->y * result->rt._13, parentScale->z * result->rt._23);
            math::MTX34Trans(world, parent, &trans);
        }
    } else if (WorldMtxAttr::IsAllScaleOne(attr)) {
        math::MTX34Mult(world, parent, &result->rt);
    } else {
        math::MTX34Copy(world, &result->rt);
        world->_03 *= parentScale->x;
        world->_13 *= parentScale->y;
        world->_23 *= parentScale->z;
        math::MTX34Mult(world, parent, world);
    }

    if (flag & ChrAnmResult::FLAG_SCALE_ONE) {
        newAttr = WorldMtxAttr::AnmScaleOne(newAttr);
        *scale = *parentScale;
    } else {
        newAttr = WorldMtxAttr::AnmNotScaleOne(newAttr);
        scale->x = parentScale->x * result->s.x;
        scale->y = parentScale->y * result->s.y;
        scale->z = parentScale->z * result->s.z;
    }

    if (flag & ChrAnmResult::FLAG_SCALE_UNIFORM) {
        newAttr = WorldMtxAttr::AnmScaleUniform(newAttr);
    } else {
        newAttr = WorldMtxAttr::AnmNotScaleUniform(newAttr);
    }
    return newAttr;
}

#pragma cplusplus reset
