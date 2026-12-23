/* game/race1/race_stage_hit__80068C28.c: Hit_IntersectTriangle. Belongs to game/race1/race_stage_hit.c, kept apart because its declarations differ from its neighbours'. */
/* 80068C28 size 0x4D4 proven: plane test and dominant axis projection of a triangle */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3d.h"
extern "C" {
/* stripped triangle vertex, also carries the triangle data */
struct TriVertex {
    VEC3 pos; /* 0x00 */
    VEC3 normal; /* 0x0C */
    u32 attr; /* 0x18 */
}; /* size 0x1C */
VEC3 Vec3_Cross(VEC3 a, VEC3 b);
VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Dot(VEC3 a, VEC3 b);

static inline f32 Abs(f32 x) {
    return FAbs(x);
}
/* tests the segment start..end against one triangle from its front side.
   rate holds the best hit so far (1 = end of the segment) and is only replaced by a nearer one */
s32 Hit_IntersectTriangle(VEC3 *start, VEC3 *end, TriVertex *tri, VEC3 *hitPos, VEC3 *hitNormal, f32 *rate) {
    VEC3 edge1 = tri[1].pos - tri[0].pos;
    VEC3 edge2 = tri[2].pos - tri[1].pos;
    VEC3 normal = Vec3_Cross(edge1, edge2);
    VEC3 vertexNormal = tri[0].normal;

    if (Vec3_Dot(Vec3_Normalize(normal), vertexNormal) < 0.0f) {
        normal *= -1.0f;
    }
    VEC3 dir = *end - *start;
    f32 speed = Vec3_Dot(normal, dir);
    if (!(speed < 0.0f)) {
        return 0;
    }
    f32 planeDist = Vec3_Dot(normal, tri[0].pos);
    f32 t = planeDist - Vec3_Dot(normal, *start);
    if (!(t <= 0.0f)) {
        return 0;
    }
    if (!(t >= speed * *rate)) {
        return 0;
    }
    t /= speed;
    VEC3 pos = *start + dir * t;
    f32 u0, u1, u2;
    f32 v0, v1, v2;

    /* leave out the axis in which the triangle is seen best */
    f32 nx = normal.x;
    f32 ny = normal.y;
    if (Abs(nx) > Abs(ny)) {
        if (Abs(normal.x) > Abs(normal.z)) {
            u0 = pos.y - tri[0].pos.y;
            u1 = tri[1].pos.y - tri[0].pos.y;
            u2 = tri[2].pos.y - tri[0].pos.y;
            v0 = pos.z - tri[0].pos.z;
            v1 = tri[1].pos.z - tri[0].pos.z;
            v2 = tri[2].pos.z - tri[0].pos.z;
        } else {
            u0 = pos.x - tri[0].pos.x;
            u1 = tri[1].pos.x - tri[0].pos.x;
            u2 = tri[2].pos.x - tri[0].pos.x;
            v0 = pos.y - tri[0].pos.y;
            v1 = tri[1].pos.y - tri[0].pos.y;
            v2 = tri[2].pos.y - tri[0].pos.y;
        }
    } else {
        if (Abs(normal.y) > Abs(normal.z)) {
            u0 = pos.x - tri[0].pos.x;
            u1 = tri[1].pos.x - tri[0].pos.x;
            u2 = tri[2].pos.x - tri[0].pos.x;
            v0 = pos.z - tri[0].pos.z;
            v1 = tri[1].pos.z - tri[0].pos.z;
            v2 = tri[2].pos.z - tri[0].pos.z;
        } else {
            u0 = pos.x - tri[0].pos.x;
            u1 = tri[1].pos.x - tri[0].pos.x;
            u2 = tri[2].pos.x - tri[0].pos.x;
            v0 = pos.y - tri[0].pos.y;
            v1 = tri[1].pos.y - tri[0].pos.y;
            v2 = tri[2].pos.y - tri[0].pos.y;
        }
    }
    f32 det = u1 * v2 - v1 * u2;
    if (det == 0.0f) {
        return 0;
    }
    det = 1.0f / det;
    f32 a = det * (u0 * v2 - v0 * u2);
    if (!(a >= 0.0f)) {
        return 0;
    }
    f32 b = det * (u1 * v0 - v1 * u0);
    if (!(b >= 0.0f)) {
        return 0;
    }
    if (!(1.0f - a - b >= 0.0f)) {
        return 0;
    }
    *rate = t;
    *hitPos = pos;
    *hitNormal = Vec3_Normalize(normal);
    return 1;
}
}
#pragma cplusplus reset
