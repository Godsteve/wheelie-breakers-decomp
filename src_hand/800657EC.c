typedef struct BikeWheelStroke {
    u8 unk0[0x20];
    /* 0x20 */ f32 boundLimit;
    /* 0x24 */ f32 reboundLimit;
    u8 unk28[0x74];
    /* 0x9C */ f32 stroke;
} BikeWheelStroke;

/* Returns the suspension travel, limited to the range from -reboundLimit to boundLimit. */
f32 BikeWheel_GetClampedStroke(BikeWheelStroke *self) {
    f32 stroke = self->stroke;

    if (stroke < -self->reboundLimit) {
        return -self->reboundLimit;
    }
    if (stroke > self->boundLimit) {
        return self->boundLimit;
    }
    return stroke;
}
