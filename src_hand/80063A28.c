typedef struct BikeEngineSpec {
    /* 0x00 */ f32 torque;
    /* 0x04 */ f32 maxRpm;
    /* 0x08 */ u32 gearCount;
    /* 0x0C */ f32 gearRatio[20];
} BikeEngineSpec; /* size 0x5C */
typedef struct BikeEngineEx {
    /* 0x00 */ BikeEngineSpec spec;
    /* 0x5C */ f32 wheelRpm;
    /* 0x60 */ f32 rpm;
    /* 0x64 */ f32 outTorque;
    /* 0x68 */ s32 gear;
    /* 0x6C */ u8 reverse;
    /* 0x6D */ u8 clutch;
    /* 0x70 */ u32 gearCount;
    /* 0x74 */ f32 accelFactor;
    /* 0x78 */ f32 maxRpm;
} BikeEngineEx;

/* Sets up a bike engine from its data: copies the data, starts in first gear and with no speed. Returns self. */
BikeEngineEx *BikeEngine_Init(BikeEngineEx *self, const BikeEngineSpec *spec) {
    self->spec = *spec;
    self->wheelRpm = 0.0f;
    self->outTorque = 0.0f;
    self->gearCount = self->spec.gearCount;
    self->maxRpm = self->spec.maxRpm;
    self->gear = 1;
    self->accelFactor = 1.0f;
    return self;
}
