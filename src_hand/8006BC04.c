void BikeCollider_RemoveContact(BikeCollider *self, s32 slot);

/* remembers a bike that was touched for 60 frames; the oldest of the four contacts gives way */
void BikeCollider_AddContact(BikeCollider *self, BikeCollider *other) {
    s32 slot = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (self->contact[i] != NULL && other->ownerId == self->contactOwner[i]) {
            if (self->contact[i] != other) {
                BikeCollider *old = self->contact[i];

                for (j = 0; j < 4; j++) {
                    if (old->contact[j] == self) {
                        old->contact[j] = NULL;
                        old->contactOwner[j] = 0;
                        old->contactTimer[j] = 0;
                        break;
                    }
                }
                self->contact[i] = other;
            }
            return;
        }
        if (self->contact[i] == NULL) {
            slot = i;
        } else if (self->contact[slot] != NULL && self->contactTimer[i] <= self->contactTimer[slot]) {
            slot = i;
        }
    }
    if (self->contact[slot] != NULL) {
        BikeCollider_RemoveContact(self, slot);
    }
    self->contact[slot] = other;
    self->contactOwner[slot] = other->ownerId;
    self->contactTimer[slot] = 60;
}
