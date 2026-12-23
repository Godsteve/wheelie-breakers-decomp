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
