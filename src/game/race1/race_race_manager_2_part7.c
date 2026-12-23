/* game/race1/race_race_manager_2_part7.c  0x800460EC-0x80046150. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 800460EC size 0x64 likely: copies the 3x4 matrix at racer +0x3CC | live: ran only where expected */
typedef struct RaceMtx { f32 m[3][4]; } RaceMtx;
typedef struct RacerMtxView { u8 unk0[0x3CC]; /* 0x3CC */ RaceMtx mtx; } RacerMtxView;

/* Returns the matrix at +0x3CC of the racer, the one the bike model is drawn with. */
RaceMtx Racer_GetMatrix3CC(RacerMtxView *self) {
    return self->mtx;
}
