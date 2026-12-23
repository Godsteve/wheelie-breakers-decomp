/* game/race1/race_stage_hit_part2.c  0x800682A4-0x800685C4. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void HitGroup_Init(HitGroup *self, s32 count, StageHit *hits);
HitGroup *HitGroup_ctor(HitGroup *self);
void *HitGroup_dtor(HitGroup *self, s32 arg1);
void __dl__FPv(s32 arg0);
void *operator_new_array(u32 size, s32 heap);

/* 800682A4 size 0x13C tested: tries the last hit triangle first, then the box tree | live: returns 0: the bike falls through the road */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
s32 Hit_IntersectTriangle(RaceVec3 *start, RaceVec3 *end, HitVertex *vertex, RaceVec3 *hitPos, RaceVec3 *hitNormal, f32 *hitRate);
s32 HitNode_CheckRay(HitNode *self, RaceVec3 *start, RaceVec3 *end, u32 mask, RaceVec3 *hitPos, RaceVec3 *hitNormal, f32 *hitRate, u32 *hitAttr);

static inline s32 StageHit_CheckTriangle(StageHit *self, HitRay *ray, HitVertex *vertex) {
    s32 result;
    u32 attr;

    if (vertex == NULL) {
        return 0;
    }
    result = 0;
    ray->hitRate = 1.0f;
    attr = vertex->attr;
    if (!(attr & 0x20000000) && !(attr & 0x10000000) && (attr & ray->mask)) {
        result = Hit_IntersectTriangle(&ray->start, &ray->end, vertex, &ray->hitPos, &ray->hitNormal, &ray->hitRate);
        if (result) {
            ray->hitAttr = attr;
            self->hitVertex = vertex;
        }
    }
    ray->hit = result;
    return result;
}

/* tries the triangle of the last frame first, then the whole box tree */
s32 StageHit_CheckRay(StageHit *self, HitRay *ray) {
    s32 hit = 0;
    HitVertex *vertex = ray->lastVertex;

    ray->hit = 0;
    if (vertex != NULL) {
        hit = StageHit_CheckTriangle(self, ray, vertex);
    }
    if (ray->hit == 0) {
        ray->lastVertex = NULL;
        ray->hitRate = 1.0f;
        hit = HitNode_CheckRay(self->nodes, &ray->start, &ray->end, ray->mask, &ray->hitPos, &ray->hitNormal, &ray->hitRate, &ray->hitAttr);
        ray->hit = hit;
        if (hit) {
            self->hitRate = ray->hitRate;
            ray->lastVertex = self->hitVertex = self->nodes->hitVertex;
        } else {
            self->hitRate = -1.0f;
        }
    }
    return hit;
}
#pragma pop

/* 800683E0 size 0x10 likely: clears count and pointer array | live: ran only where expected */
HitGroup *HitGroup_ctor(HitGroup *self) {
    self->count = 0;
    self->hits = NULL;
    return self;
}

/* 800683F0 size 0x68 likely: deletes the pointer array | live: ran only where expected */
void *HitGroup_dtor(HitGroup *self, s32 arg1) {
    StageHit **temp_r3;

    if (self != NULL) {
        temp_r3 = self->hits;
        if (temp_r3 != NULL) {
            __dl__FPv((s32) temp_r3);
            self->hits = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 80068458 size 0x16C proven: builds an array of pointers to StageHit objects of 0x28 bytes */
/* Makes a group from an array of collision objects by storing a pointer to each of them. */
void HitGroup_Init(HitGroup *self, s32 count, StageHit *hits) {
    s32 i;

    self->count = count;
    self->hits = operator_new_array(count * sizeof(StageHit *), 0);
    for (i = 0; i < count; i++) {
        self->hits[i] = &hits[i];
    }
}
