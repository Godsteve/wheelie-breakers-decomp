/* game/engine/race_racer_part6.c  0x8002A1BC-0x8002A234. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"


/* 8002A1BC size 0x78 proven: from engine and wheel radius */
typedef struct BikeEngine { u8 unk0[0x78]; f32 maxRpm; } BikeEngine;
f32 BikeEngine_GetTopGearRatio(void *engine);

/* Returns the top speed that the engine and gears allow, in metres per second. */
f32 Racer_GetMaxSpeed(Racer *self) {
    f32 maxRpm = ((BikeEngine *)self->engine)->maxRpm;
    f32 ratio = BikeEngine_GetTopGearRatio(self->engine);
    f32 radius = *(f32 *)self->wheels[1];

    /* Wheel circumference times wheel turns per second at 95 % of the highest engine speed in the top gear. */
    return 3.1415927f * (2.0f * (0.95f * maxRpm * radius)) / (60.0f * ratio);
}
