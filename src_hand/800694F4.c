void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void *HitRay_ctor(void);

typedef struct BikeCollPointList {
    RaceVec3 point[10];
} BikeCollPointList;

/* first part of BikeCollider, copied from BikeParam */
typedef struct BikeColliderSpec {
    RaceVec3 offset; /* 0x0 */
    RaceVec3 size; /* 0xC */
    u32 pointCount; /* 0x18 */
    f32 defPowCoeff; /* 0x1C */
    f32 dumpCoeff; /* 0x20 */
    f32 fricCoeff; /* 0x24 */
    BikeCollPointList localPoint; /* 0x28 */
} BikeColliderSpec; /* size 0xA0 */

/* Fills in the collision part of a bike from its data: box offset and size, force factors and the list of test
 * points. One ray is created for each test point. */
void BikeCollider_Init(BikeCollider *self, const BikeColliderSpec *spec, f32 timeStep, s32 ownerId) {
    u32 count;
    u32 i;

    self->offset = spec->offset;
    self->size = spec->size;
    self->pointCount = spec->pointCount;
    self->defPowCoeff = spec->defPowCoeff;
    self->dumpCoeff = spec->dumpCoeff;
    self->fricCoeff = spec->fricCoeff;
    *(BikeCollPointList *)self->localPoint = spec->localPoint;
    self->ownerId = ownerId;
    /* Updates per second. */
    self->rate = 1.0f / timeStep;
    self->activePointCount = self->pointCount;
    /* Every point starts at its place on the bike. */
    for (i = 0; i < self->pointCount; i++) {
        RaceVec3 zero;

        self->points[i].localPos.x = self->localPoint[i].x;
        self->points[i].localPos.y = self->localPoint[i].y;
        self->points[i].localPos.z = self->localPoint[i].z;
        /* This field is called velocity here, but in the running game it was seen to be an offset in metres. */
        zero.x = 0.0f; zero.y = 0.0f; zero.z = 0.0f;
        self->points[i].velocity.x = zero.x;
        self->points[i].velocity.y = zero.y;
        self->points[i].velocity.z = zero.z;
    }
    /* One ray per point; 0x10 extra bytes hold the array header. */
    count = self->pointCount;
    self->rayCount = count;
    self->rays = __construct_new_array(operator_new_array(count * sizeof(HitRay) + 0x10, 1), HitRay_ctor, NULL, sizeof(HitRay), count);
}
