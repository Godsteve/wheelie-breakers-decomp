/* game/race1/race_bike_collision__8006C154.c: RaceCollision_CheckPairs. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 8006C154 size 0x1C4 tested: sweep and prune over z and x | live: off: bikes pass through each other */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" {
void qsort(void *base, u32 count, u32 size, s32 (*compare)(const void *a, const void *b));
s32 BikeBounds_CompareMinZ(const void *a, const void *b);
s32 BikeBounds_CompareMinX(const void *a, const void *b);
void RaceCollision_CheckPair(RaceCollision *self, BikeBounds *a, BikeBounds *b);
void BikeCollider_NotifyPartners(BikeCollider *self);

}

/* sorts the bikes along z, then tests each group that overlaps along z in the order of x */
extern "C" void RaceCollision_CheckPairs(RaceCollision *self, s32 count) {
    s32 end;
    f32 maxZ;
    s32 isApart;
    s32 j;
    s32 k;
    s32 i;

    qsort(self->bounds, count, sizeof(BikeBounds), BikeBounds_CompareMinZ);
    maxZ = self->bounds[0].maxZ;
    i = 0;
    while (i < count) {
        for (end = i + 1; end < count; end++) {

            isApart = maxZ < self->bounds[end].minZ;
            maxZ = maxZ > self->bounds[end].maxZ ? maxZ : self->bounds[end].maxZ;
            if (isApart) {
                break;
            }
        }
        if (end - i >= 2) {
            qsort(&self->bounds[i], end - i, sizeof(BikeBounds), BikeBounds_CompareMinX);
            for (; i < end; i++) {
                for (s32 j = i + 1; j < end; j++) {
                    BikeBounds *const bounds = self->bounds;

                    if (bounds[i].entry->collider->ownerId != bounds[j].entry->collider->ownerId) {
                        if (bounds[i].maxX < bounds[j].minX) {
                            break;
                        }
                        if (!(bounds[j].maxZ < bounds[i].minZ) && !(bounds[i].maxZ < bounds[j].minZ)) {
                            RaceCollision_CheckPair(self, &bounds[i], &bounds[j]);
                        }
                    }
                }
            }
        }
        i = end;
    }
    for (s32 k = 0; k < count; k++) {
        if (self->bounds[k].entry->checkPairs) {
            BikeCollider_NotifyPartners(self->bounds[k].entry->collider);
        }
    }
}
#pragma cplusplus reset
