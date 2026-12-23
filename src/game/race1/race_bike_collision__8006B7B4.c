/* game/race1/race_bike_collision__8006B7B4.c: BikeCollider_NotifyPartners. Belongs to game/race1/race_bike_collision.c, kept apart because its declarations differ from its neighbours'. */
/* 8006B7B4 size 0x8C likely: enters both bikes in each other's contact list | live: ran only where expected */
#include "wb/race1.h"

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
