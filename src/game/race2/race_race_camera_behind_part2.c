/* game/race2/race_race_camera_behind_part2.c  0x80097BE8-0x80097C4C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"


/* 80097BE8 size 0x64 tested: renamed after live tests of the functions around it */
typedef struct Mtx34 { f32 m[3][4]; } Mtx34;
typedef struct RacerMtx {
    u8 unk0[0x39C];
    Mtx34 headingMtx; /* 0x39C */
} RacerMtx;

/* Returns a copy of the matrix with the racer's position and heading. */
Mtx34 Racer_GetHeadingMtx(RacerMtx *self) {
    return self->headingMtx;
}
