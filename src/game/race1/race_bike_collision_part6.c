/* game/race1/race_bike_collision_part6.c  0x8006BC04-0x8006BF34. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 BikeBounds_CompareMinX(f32 *arg0, f32 *arg1);
s32 BikeBounds_CompareMinZ(BikeBounds *self, void *arg1);
void BikeBounds_ctor(void);
void BikeCollider_AddContact(BikeCollider *self, BikeCollider *other);
void BikeCollider_RemoveContact(BikeCollider *self, s32 slot);
void RaceCollision_Add(RaceCollision *self, BikeCollider *collider, u8 checkPairs, u8 checkStage, u32 mask);
void RaceCollision_Clear(s32 *arg0);
void RaceCollision_SetHitGroup(RaceCollision *self, s32 arg1);
RaceCollision *RaceCollision_ctor(RaceCollision *self);
void *RaceCollision_dtor(RaceCollision *self, s32 mode);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void __dl__FPv(s32 arg0);
void operator_delete_array(s32 arg0);
void *operator_new_array(u32 size, s32 heap);

/* 8006BC04 size 0x150 tested: four contact slots with a 60 frame life | live: off: contact slots stay empty */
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

/* 8006BD54 size 0x24 proven: qsort callback on the second float */
s32 BikeBounds_CompareMinZ(BikeBounds *self, void *arg1) {
    f32 temp_f0;
    f32 temp_f1;

    temp_f1 = self->minZ;
    temp_f0 = M2C_FIELD(arg1, f32 *, 4);
    if (temp_f1 < temp_f0) {
        return -1;
    }
    return temp_f1 > temp_f0;
}

/* 8006BD78 size 0x24 proven: qsort callback on the first float */
s32 BikeBounds_CompareMinX(f32 *arg0, f32 *arg1) {
    f32 temp_f0;
    f32 temp_f1;

    temp_f1 = *arg0;
    temp_f0 = *arg1;
    if (temp_f1 < temp_f0) {
        return -1;
    }
    return temp_f1 > temp_f0;
}

/* 8006BD9C size 0x6C likely: two arrays of ten entries | live: ran only where expected */
#define BikeBounds_ctor ((void * (*)(BikeBounds *self))BikeBounds_ctor)
/* Constructor of the race collision. Makes room for 10 bikes and their bounds. */
RaceCollision *RaceCollision_ctor(RaceCollision *self) {
    self->count = 0;
    self->entries = operator_new_array(10 * sizeof(CollisionEntry), 1);
    self->bounds = __construct_new_array(operator_new_array(10 * sizeof(BikeBounds) + 0x10, 1), BikeBounds_ctor, NULL, sizeof(BikeBounds), 10);
    return self;
}
#undef BikeBounds_ctor

/* 8006BE08 size 0x4 proven: empty element constructor of the bounds array */
void BikeBounds_ctor(void) {

}

/* 8006BE0C size 0x88 likely: deletes both arrays | live: ran only where expected */
/* Destructor of the race collision. Frees both arrays; with mode above 0 the object itself too. */
void *RaceCollision_dtor(RaceCollision *self, s32 mode) {
    BikeBounds *bounds;

    if (self != NULL) {
        if (self->entries != NULL) {
            operator_delete_array(self->entries);
            self->entries = NULL;
        }
        bounds = self->bounds;
        if (bounds != NULL) {
            if (bounds != NULL) {
                /* The array begins 0x10 bytes earlier, where the compiler keeps its size. */
                operator_delete_array((u8 *)bounds - 0x10);
            }
            self->bounds = NULL;
        }
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 8006BE94 size 0x8 likely: stores +8 | live: ran only where expected */
void RaceCollision_SetHitGroup(RaceCollision *self, s32 arg1) {
    self->hitGroup = (HitGroup *) arg1;
}

/* 8006BE9C size 0xC tested: count = 0 | live: off: collider count stays 8 */
void RaceCollision_Clear(s32 *arg0) {
    *arg0 = 0;
}

/* 8006BEA8 size 0x8C tested: adds a collider with its pair and stage test flags | live: off: collider count 0 */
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
