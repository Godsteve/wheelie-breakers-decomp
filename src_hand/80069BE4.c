/* Forgets for every test point which other bike it touched. */
void BikeCollider_ClearPointPartners(BikeCollider *self) {
    u32 i;

    for (i = 0; i < self->activePointCount; i++) {
        self->points[i].partner = NULL;
    }
}
