/* game/race1/race_stage_hit__800685C4.c: HitGroup_CheckRay. Belongs to game/race1/race_stage_hit.c, kept apart because its declarations differ from its neighbours'. */
/* 800685C4 size 0x164 tested: nearest hit over all StageHit objects | live: returns 0: the bike falls through the road */
#include "wb/race1.h"

#pragma use_lmw_stmw off
s32 StageHit_CheckRay(StageHit *self, HitRay *ray);

/* nearest hit of all course parts; hideHit marks the triangle so that later rays skip it */
s32 HitGroup_CheckRay(HitGroup *self, HitRay *ray, s32 hideHit) {
    RaceVec3 pos;
    RaceVec3 normal;
    f32 rate = -1.0f;
    s32 hit = 0;
    u32 attr = 0;
    HitVertex *vertex = NULL;
    s32 i;

    ray->hitRate = 1.0f;
    for (i = 0; i < self->count; i++) {
        if (StageHit_CheckRay(self->hits[i], ray)) {
            f32 hitRate = ray->hitRate;

            hit = 1;
            if (-1.0f == rate || rate > hitRate) {
                rate = hitRate;
                pos.x = ray->hitPos.x;
                pos.y = ray->hitPos.y;
                pos.z = ray->hitPos.z;
                normal.x = ray->hitNormal.x;
                normal.y = ray->hitNormal.y;
                normal.z = ray->hitNormal.z;
                attr = ray->hitAttr;
                vertex = ray->lastVertex;
            }
        }
    }
    if (hit) {
        ray->hitPos.x = pos.x;
        ray->hitPos.y = pos.y;
        ray->hitPos.z = pos.z;
        ray->hitNormal.x = normal.x;
        ray->hitNormal.y = normal.y;
        ray->hitNormal.z = normal.z;
        ray->hitRate = rate;
        ray->hitAttr = attr;
        ray->lastVertex = vertex;
    }
    if (hideHit && vertex != NULL) {
        vertex->attr |= 0x10000000;
    }
    return hit;
}
