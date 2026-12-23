/* game/race1/race_bike_collision_part5.c  0x8006B840-0x8006B914. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s16 BikeCollider_GetContactRacerNo(BikeCollider *self);
void BikeCollider_RemoveContact(BikeCollider *self, s32 slot);

/* 8006B840 size 0x4C likely: racer number of the first contact, -1 when none | live: ran only where expected */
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

/* 8006B88C size 0x88 tested: removes contact i on both sides | live: off: contact timer runs to -217, contact stays */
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
