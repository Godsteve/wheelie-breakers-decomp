/* game/engine/race_racer_duel_part4.c  0x80033F2C-0x80033FF4. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

Mtx34f Racer_GetMtx(Racer *self);

/* 80033F2C size 0x64 proven: copies matrix 30C */
/* Returns the world matrix of the racer. */
Mtx34f Racer_GetMtx(Racer *self) {
    return self->worldMtx;
}

/* 80033F90 size 0x64 proven: copies matrix 140 */
typedef struct RaceMonsterView { u8 unk0[0x140]; Mtx34f worldMtx; } RaceMonsterView;

/* Returns the world matrix of the monster. */
Mtx34f RaceMonster_GetMtx(RaceMonsterView *self) {
    return self->worldMtx;
}
