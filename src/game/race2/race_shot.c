/* game/race2/race_shot.c  0x8009A1B8-0x8009A2B4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

M2C_UNK Mtx34_ctor(s32);
s32 Mtx34_dtor(s32 arg0, s32 arg1);
void Shot_Release(Shot *self);
void Shot_SetFiles(Shot *self, s32 arg1);
void Shot_SetOwner(Shot *self, s32 arg1);
void Shot_SetRace(Shot *self, s32 arg1);
void Shot_SetStage(Shot *self, s32 arg1);
void *Shot_ctor(void *arg0);
s32 Shot_dtor(Shot *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 8009A1B8 size 0x68 proven: array ctor of 50 x 0x140 objects made in race init 8003D1CC */
void *Shot_ctor(void *arg0) {
    Mtx34_ctor(arg0 + 0x30);
    Mtx34_ctor(arg0 + 0x60);
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x110) = 1;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 0x13C) = 0;
    M2C_FIELD(arg0, s32 *, 0x138) = 0;
    return arg0;
}

/* 8009A220 size 0x6C proven: array dtor passed with Shot_ctor */
s32 Shot_dtor(Shot *self, s32 arg1) {
    if (self != NULL) {
        Shot_Release(self);
        Mtx34_dtor((s32) self->drawMtx[0], -1);
        Mtx34_dtor((s32) self->mtx[0], -1);
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return (s32) self;
}

/* 8009A28C size 0x8 likely: race init passes race+28; +104 later used in ground/wall hit test 80050C80 | live: ran only where expected */
void Shot_SetStage(Shot *self, s32 arg1) {
    self->course = (void *) arg1;
}

/* 8009A294 size 0x8 proven: race init passes the race itself (+108) */
void Shot_SetRace(Shot *self, s32 arg1) {
    self->race = (void *) arg1;
}

/* 8009A29C size 0x8 proven: race init passes RaceFiles (+100) */
void Shot_SetFiles(Shot *self, s32 arg1) {
    self->files = (void *) arg1;
}

/* 8009A2A4 size 0x10 proven: racer who fires (+FC), clears 13C */
void Shot_SetOwner(Shot *self, s32 arg1) {
    self->owner = (void *) arg1;
    self->canHitOwner = 0;
}
