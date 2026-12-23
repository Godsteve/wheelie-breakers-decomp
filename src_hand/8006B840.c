/* Returns the racer number of the first bike in contact, or -1 when there is none. */
s16 BikeCollider_GetContactRacerNo(BikeCollider *self) {
    s16 racerNo = -1;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (self->contact[i] != NULL) {
            racerNo = ((BikeCollider *)self->contact[i])->ownerId;
            break;
        }
    }
    return racerNo;
}
