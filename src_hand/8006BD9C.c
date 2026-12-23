void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void *BikeBounds_ctor(BikeBounds *self);

/* Constructor of the race collision. Makes room for 10 bikes and their bounds. */
RaceCollision *RaceCollision_ctor(RaceCollision *self) {
    self->count = 0;
    self->entries = operator_new_array(10 * sizeof(CollisionEntry), 1);
    self->bounds = __construct_new_array(operator_new_array(10 * sizeof(BikeBounds) + 0x10, 1), BikeBounds_ctor, NULL, sizeof(BikeBounds), 10);
    return self;
}
