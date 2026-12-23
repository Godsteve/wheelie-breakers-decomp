/* game/race1/race_race_ai_ctrl_part2.c  0x800559F0-0x80055A54. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 800559F0 size 0x64 likely: copies the 3x4 matrix at racer +0x36C | live: ran only where expected */
typedef struct RaceMtx { f32 m[3][4]; } RaceMtx;
typedef struct RacerMtxView { u8 unk0[0x36C]; /* 0x36C */ RaceMtx mtx; } RacerMtxView;

/* Returns the matrix at +0x36C of the racer, the matrix of the body. */
RaceMtx Racer_GetMatrix36C(RacerMtxView *self) {
    return self->mtx;
}
