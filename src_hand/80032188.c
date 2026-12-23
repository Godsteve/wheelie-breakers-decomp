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
