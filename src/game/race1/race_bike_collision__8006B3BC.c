/* game/race1/race_bike_collision__8006B3BC.c: BikeCollider_CheckRaysAgainstBox. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 8006B3BC size 0x3F8 tested: tests points of another bike against this box | live: off: bikes pass through each other */
#include "wb/race1.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct Mtx34f {
    f32 m[3][4];
} Mtx34f;
/* ray in the space of the box, whose sides are at -1 and 1 */
typedef struct BoxSegment {
    RaceVec3 start; /* 0x0 */
    RaceVec3 end; /* 0xC */
    u32 startOut; /* 0x18 sides that the point is outside of: 1, 2, 4 above; 0x10, 0x20, 0x40 below */
    u32 endOut; /* 0x1C */
} BoxSegment; /* size 0x20 */

void Mtx34_ctor(Mtx34f *self);
void Mtx34_dtor(Mtx34f *self, s32 mode);
void Mtx34_SetScale(Mtx34f *self, const RaceVec3 *scale);
Mtx34f *Mtx34_MultAssign(Mtx34f *self, const Mtx34f *other);
void Mtx34_Translate(Mtx34f *self, const RaceVec3 *trans);
void Mtx34_Scale(Mtx34f *self, const RaceVec3 *scale);
void Mtx34_MultVec(RaceVec3 *out, const Mtx34f *self, const RaceVec3 *vec);
void Vec3_Normalize(RaceVec3 *out, RaceVec3 *self);
s32 BikeCollider_ClipSegment(BoxSegment *segment, HitRay *ray, RaceVec3 *hitPos, f32 *side, s32 *axis);

static inline void GetOutside(const RaceVec3 *pos, u32 *out) {
    *out = 0;
    if (pos->x > 1.0f) {
        *out |= 1;
    } else if (pos->x < -1.0f) {
        *out |= 0x10;
    }
    if (pos->y > 1.0f) {
        *out |= 2;
    } else if (pos->y < -1.0f) {
        *out |= 0x20;
    }
    if (pos->z > 1.0f) {
        *out |= 4;
    } else if (pos->z < -1.0f) {
        *out |= 0x40;
    }
}

/* tests the rays with the box of the bike; both ends are taken into the space of the box, the start with the last matrix */
s32 BikeCollider_CheckRaysAgainstBox(BikeCollider *self, s32 rayCount, HitRay *rays) {
    BoxSegment segments[10];
    s32 inside;
    s32 j;
    HitRay *ray;
    s32 i;
    s32 k;
    s32 hit;
    RaceVec3 hitPos;

    for (j = 0, ray = rays; j < rayCount; j++, ray++) {
        RaceVec3 pos;

        Mtx34_MultVec(&pos, (Mtx34f *)self->prevInvMtx, &ray->start);
        segments[j].start.x = pos.x;
        segments[j].start.y = pos.y;
        segments[j].start.z = pos.z;
        GetOutside(&segments[j].start, &segments[j].startOut);
        ray->hitRate = 2.0f;
        ray->hit = 0;
    }
    inside = 1;
    for (i = 0, ray = rays; i < rayCount; ray++, i++) {
        RaceVec3 pos;

        Mtx34_MultVec(&pos, (Mtx34f *)self->invMtx, &ray->end);
        segments[i].end.x = pos.x;
        segments[i].end.y = pos.y;
        segments[i].end.z = pos.z;
        GetOutside(&segments[i].end, &segments[i].endOut);
        inside = (inside & ((segments[i].startOut & segments[i].endOut) != 0)) != 0;
    }
    if (inside) {
        return 0;
    }
    hit = 0;
    for (k = 0; k < rayCount; k++) {
        RaceVec3 scale;
        RaceVec3 pos;
        RaceVec3 unit;
        RaceVec3 normal;
        f32 side;
        s32 axis;

        if (!(segments[k].startOut & ~segments[k].endOut)) {
            rays++;
            continue;
        }
        if (BikeCollider_ClipSegment(&segments[k], rays, &hitPos, &side, &axis)) {
            Mtx34f mtx;
            f32 size;

            Mtx34_ctor(&mtx);
            size = self->scale;
            scale.x = size;
            scale.y = size;
            scale.z = size;
            Mtx34_SetScale(&mtx, &scale);
            Mtx34_MultAssign(&mtx, (Mtx34f *)self->mtx);
            Mtx34_Translate(&mtx, &self->offset);
            Mtx34_Scale(&mtx, &self->size);
            Mtx34_MultVec(&pos, &mtx, &hitPos);
            rays->hitPos.x = pos.x;
            rays->hitPos.y = pos.y;
            rays->hitPos.z = pos.z;
            rays->hitNormal.x = side * self->mtx[0][axis];
            rays->hitNormal.y = side * self->mtx[1][axis];
            rays->hitNormal.z = side * self->mtx[2][axis];
            normal = rays->hitNormal;
            Vec3_Normalize(&unit, &normal);
            hit = 1;
            rays->hitNormal.x = unit.x;
            rays->hitNormal.y = unit.y;
            rays->hitNormal.z = unit.z;
            Mtx34_dtor(&mtx, -1);
        }
        rays++;
    }
    return hit;
}
