/* game/engine/race_racer_part13.c  0x80031554-0x80031568. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void __sinit_racer_cpp(void);
extern f32 g_driftAngleStep;
extern f32 g_driftMaxAngle;

/* 80031554 size 0x14 proven: writes 803B1EF0 and 803B1EF4 */
void __sinit_racer_cpp(void) {
    g_driftMaxAngle = 0.34906587f;
    g_driftAngleStep = 0.0034906587f;
}
