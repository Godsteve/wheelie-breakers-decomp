/* Adds a contact to both bikes for each test point that hit another bike. */
void BikeCollider_NotifyPartners(BikeCollider *self) {
    u32 i;
    BikeCollider *partner;

    if (self->hitMask != 0) {
        for (i = 0; i < self->activePointCount; i++) {
            /* Bit i is set when test point i hit something. */
            if (self->hitMask & (1 << i)) {
                partner = self->points[i].partner;
                if (partner != NULL) {
                    BikeCollider_AddContact(self, partner);
                    BikeCollider_AddContact(partner, self);
                }
            }
        }
    }
}
