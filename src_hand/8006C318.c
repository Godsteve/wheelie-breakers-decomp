s32 BikeCollider_CheckRaysAgainstBox(BikeCollider *self, s32 rayCount, HitRay *rays);
s32 BikeCollider_ApplyHits(BikeCollider *self, s32 mode, BikeCollider *other);

/* Tests two bikes against each other in both directions: the rays of one against the box of the other. Skipped
 * when either of them has the bike test switched off. */
void RaceCollision_CheckPair(RaceCollision *self, BikeBounds *a, BikeBounds *b) {
    BikeCollider *colliderA;
    BikeCollider *colliderB;

    CollisionEntry *entryA = a->entry;
    CollisionEntry *entryB;

    if (!entryA->checkPairs || !(entryB = b->entry)->checkPairs) {
        return;
    }
    {
        colliderB = entryB->collider;
        colliderA = entryA->collider;
        if (BikeCollider_CheckRaysAgainstBox(colliderA, colliderB->rayCount, colliderB->rays)) {
            BikeCollider_ApplyHits(colliderB, 0, colliderA);
        }
        if (BikeCollider_CheckRaysAgainstBox(colliderB, colliderA->rayCount, colliderA->rays)) {
            BikeCollider_ApplyHits(colliderA, 0, colliderB);
        }
    }
}
