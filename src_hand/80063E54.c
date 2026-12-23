typedef struct BikeEngineGears {
    /* 0x00 */ f32 torque;
    /* 0x04 */ f32 maxTorque;
    /* 0x08 */ u32 gearCount;
    /* 0x0C */ f32 gearRatio[20];
} BikeEngineGears;

/* Returns the ratio of the highest gear. A ratio that is not above 0 ends the list early. */
f32 BikeEngine_GetTopGearRatio(BikeEngineGears *self) {
    f32 ratio = self->gearRatio[1];
    u32 i;

    for (i = 2; i < self->gearCount; i++) {
        if (!(self->gearRatio[i] > 0.0f)) {
            break;
        }
        ratio = self->gearRatio[i];
    }
    return ratio;
}
