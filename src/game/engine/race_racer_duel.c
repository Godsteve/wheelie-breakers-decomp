/* game/engine/race_racer_duel.c  0x80032188-0x800323E4. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CRaceCardMotion_dtor(void *self, s16 inCharge);
void *Effect_dtor(Effect *self, s16 inCharge);
void Mtx34_dtor(Mtx34f *self, s16 inCharge);
void RacerDuel_SetOwner(RacerDuel *self, s32 arg1, void *arg2);
RacerDuel *RacerDuel_dtor(RacerDuel *self, s16 inCharge);
void RacerEffect_dtor(void *self, s16 inCharge);
void __destroy_arr(void *array, void *dtor, u32 size, u32 count);
void __dl__FPv(void *p);

/* 80032188 size 0x118 proven: clears fields, creates two effect models */
void Mtx34_ctor(Mtx34f *self);
void dtor_8001DA74(Mtx34f *self, s16 inCharge);
void __construct_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
void *operator_new(u32 size, s32 heap);
void *RacerEffect_ctor(void *self);
void *CRaceCardMotion_ctor(void *self);

/* the barrier entry i, seen from the address self + 4 * i */
typedef struct BarrierView { u8 unk0[0x3C]; s32 type[2]; void *model[2]; } BarrierView;

/* Constructor of the card game state of a racer. It creates the model effect, two card effects and two
 * barriers; the values of the race are set in RacerDuel_Reset. */
RacerDuel *RacerDuel_ctor(RacerDuel *self) {
    void *object;
    s32 i;

    Mtx34_ctor(&self->mtx2FC);
    Mtx34_ctor(&self->mtx32C);
    Mtx34_ctor(&self->mtx35C);
    __construct_array(self->barrierMtx, Mtx34_ctor, dtor_8001DA74, sizeof(Mtx34f), 2);
    object = operator_new(0x30, 1);
    if (object != NULL) {
        object = RacerEffect_ctor(object);
    }
    self->modelEffect = object;
    /* Two objects for the pictures of magic and trap cards. */
    object = operator_new(0x7C, 1);
    if (object != NULL) {
        object = CRaceCardMotion_ctor(object);
    }
    self->magicEffects[0] = object;
    object = operator_new(0x7C, 1);
    if (object != NULL) {
        object = CRaceCardMotion_ctor(object);
    }
    self->magicEffects[1] = object;
    self->effect = NULL;
    self->unk12C = 0;
    /* Two barrier objects, both without a type at first. */
    for (i = 0; i < 2; i++) {
        object = operator_new(0x7C, 1);
        if (object != NULL) {
            object = CRaceCardMotion_ctor(object);
        }
        ((BarrierView *)((u8 *)self + i * 4))->model[0] = object;
        ((BarrierView *)((u8 *)self + i * 4))->type[0] = 0;
    }
    return self;
}

/* 800322A0 size 0x128 proven: deletes them */
/* Destructor of the card game state: frees the effect objects and barriers. The object itself is freed when
 * inCharge is above 0. */
RacerDuel *RacerDuel_dtor(RacerDuel *self, s16 inCharge) {
    s32 i;

    if (self != NULL) {
        if (self->modelEffect != NULL) {
            RacerEffect_dtor(self->modelEffect, 1);
            self->modelEffect = NULL;
        }
        if (self->magicEffects[0] != NULL) {
            CRaceCardMotion_dtor(self->magicEffects[0], 1);
            self->magicEffects[0] = NULL;
        }
        if (self->magicEffects[1] != NULL) {
            CRaceCardMotion_dtor(self->magicEffects[1], 1);
            self->magicEffects[1] = NULL;
        }
        for (i = 0; i < 2; i++) {
            if (self->barrierModels[i] != NULL) {
                CRaceCardMotion_dtor(self->barrierModels[i], 1);
                self->barrierModels[i] = NULL;
            }
        }
        if (self->effect != NULL) {
            Effect_dtor(self->effect, 1);
            self->effect = NULL;
        }
        __destroy_arr(self->barrierMtx, Mtx34_dtor, sizeof(Mtx34f), 2);
        Mtx34_dtor(&self->mtx35C, -1);
        Mtx34_dtor(&self->mtx32C, -1);
        Mtx34_dtor(&self->mtx2FC, -1);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800323C8 size 0x1C proven: racer, manager and index */
void RacerDuel_SetOwner(RacerDuel *self, s32 arg1, void *arg2) {
    M2C_FIELD(self, s32 *, 0x4C) = arg1;
    self->racer = (Racer *) arg2;
    self->monster = M2C_FIELD(arg2, void **, 0x14);
    self->racerIndex = (s16) M2C_FIELD(arg2, s32 *, 0x2C);
}
