/* Adds a bike to the collision tests. checkPairs switches the test against other bikes, checkStage the test
 * against the course; mask is stored for the course test. A bike already in the list or an 11th bike is
 * ignored. */
void RaceCollision_Add(RaceCollision *self, BikeCollider *collider, u8 checkPairs, u8 checkStage, u32 mask) {
    s32 i;

    if (self->count < 10) {
        for (i = 0; i < self->count; i++) {
            if (self->entries[i].collider == collider) {
                return;
            }
        }
        self->entries[self->count].collider = collider;
        self->entries[self->count].checkPairs = checkPairs;
        self->entries[self->count].checkStage = checkStage;
        self->entries[self->count].mask = mask;
        self->count++;
    }
}
