/* game/race1/race_bike_collision__8006BF34.c: RaceCollision_Resolve. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 8006BF34 size 0x220 likely: whole collision step for one frame | live: ran only where expected */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" {
/* corner of a box on the ground */
typedef struct RaceVec2 {
    f32 x; /* 0x0 */
    f32 z; /* 0x4 */
} RaceVec2; /* size 0x8 */

/* BikeBounds with its corners as units */
typedef struct BikeBoundsRect {
    RaceVec2 min; /* 0x0 */
    RaceVec2 max; /* 0x8 */
    CollisionEntry *entry; /* 0x10 */
} BikeBoundsRect; /* size 0x14 */

s32 BikeCollider_MakeRays(BikeCollider *self, u32 mask);
void BikeCollider_CalcBounds(BikeCollider *self);
void BikeCollider_ClearPointPartners(BikeCollider *self);
RaceVec2 BikeCollider_GetSweptMin(BikeCollider *self);
RaceVec2 BikeCollider_GetSweptMax(BikeCollider *self);
void RaceCollision_CheckPairs(RaceCollision *self, s32 count);
void HitGroup_CheckRays(HitGroup *self, s32 rayCount, HitRay *rays);
void BikeCollider_FinishRays(BikeCollider *self);
s32 BikeCollider_ApplyHits(BikeCollider *self, s32 mode, BikeCollider *other);
void BikeCollider_RecheckStageHits(BikeCollider *self, HitGroup *hitGroup);
void BikeCollider_CalcResponse(BikeCollider *self, s32 checkPairs);

}

/* one collision step: bike against bike, bike against course, then the push of every bike */
extern "C" void RaceCollision_Resolve(RaceCollision *self) {
    BikeBoundsRect *bounds;
    for (s32 i = 0; i < self->count; i++) {
        CollisionEntry *entry = &self->entries[i];

        if (entry->checkPairs || entry->checkStage) {
            entry->rayCount = BikeCollider_MakeRays(entry->collider, entry->mask);
        }
        if (entry->checkPairs) {
            BikeCollider_CalcBounds(entry->collider);
        }
        BikeCollider_ClearPointPartners(entry->collider);
    }
    s32 pairCount = 0;
    for (s32 i = 0; i < self->count; i++) {
        CollisionEntry *entry = &self->entries[i];

        if (entry->checkPairs) {
            BikeCollider *collider = entry->collider;
            RaceVec2 min = BikeCollider_GetSweptMin(collider);
            bounds = (BikeBoundsRect *)self->bounds;
            bounds[pairCount].min.x = min.x;
            bounds[pairCount].min.z = min.z;
            RaceVec2 max = BikeCollider_GetSweptMax(collider);
            bounds = (BikeBoundsRect *)self->bounds;
            bounds[pairCount].max.x = max.x;
            bounds[pairCount].max.z = max.z;
            self->bounds[pairCount].entry = entry;
            pairCount++;
        }
    }
    if (pairCount > 1) {
        RaceCollision_CheckPairs(self, pairCount);
    }
    for (s32 i = 0; i < self->count; i++) {
        CollisionEntry *entry = &self->entries[i];

        if (entry->checkStage) {
            HitGroup_CheckRays(self->hitGroup, entry->rayCount, entry->collider->rays);
            BikeCollider_FinishRays(entry->collider);
            if (BikeCollider_ApplyHits(entry->collider, 1, NULL) > 0) {
                BikeCollider_RecheckStageHits(entry->collider, self->hitGroup);
            }
        }
    }
    for (s32 i = 0; i < self->count; i++) {
        CollisionEntry *entry = &self->entries[i];

        if (entry->checkPairs || entry->checkStage) {
            BikeCollider_CalcResponse(entry->collider, entry->checkPairs);
        } else {
            entry->collider->pointsValid = 0;
        }
    }
}
#pragma cplusplus reset
