/* Ends one contact. The entry is removed on both sides. */
void BikeCollider_RemoveContact(BikeCollider *self, s32 slot) {
    BikeCollider *other = self->contact[slot];
    s32 i;

    for (i = 0; i < 4; i++) {
        if (other->contact[i] == self) {
            other->contact[i] = NULL;
            other->contactOwner[i] = 0;
            other->contactTimer[i] = 0;
        }
    }
    self->contact[slot] = NULL;
    self->contactOwner[slot] = 0;
    self->contactTimer[slot] = 0;
}
