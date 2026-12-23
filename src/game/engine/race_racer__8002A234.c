/* game/engine/race_racer__8002A234.c: Racer_GetTurnRadius. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002A234 size 0xB8 tested: live test: The C code returns v*v/a with a = grip force/mass, not v*v/(2a). Live: 104.7 at speed 45 and 417.3 at 90. The only caller stores it as radius and computes 360*v/(2*pi*radius). I did not rep */
#include "wb/engine.h"

typedef struct BikeParam { u8 unk0[0x18]; f32 mass; } BikeParam;
f32 BikeWheel_GetGripForce(void *wheel);

/* Returns the radius of the tightest curve the bike can drive at this speed, from the grip of the wheels. */
f32 Racer_GetTurnRadius(Racer *self, f32 speed) {
    f32 decel = 0.0f;
    s32 i;

    for (i = 0; i < 2; i++) {
        f32 scale = 1.0f;

        /* The second wheel counts only 80 %. */
        if (i == 1) {
            scale = 0.8f;
        }
        decel += scale * BikeWheel_GetGripForce(self->wheels[i]);
    }
    /* Force divided by mass gives the largest sideways acceleration; radius = speed squared / acceleration. */
    decel /= ((BikeParam *)self->bikeParam)->mass;
    return speed * speed / decel;
}
