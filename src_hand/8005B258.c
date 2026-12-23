typedef struct CRaceBikeCtrlBaseEx {
    /* 0x0 */ void **vtable;
    /* 0x4 */ u8 unk4[0x4];
    /* 0x8 */ s16 disabledButtons;
} CRaceBikeCtrlBaseEx;
extern void *CRaceBikeCtrlBase_vtable[];

/* Constructor of the base class of all bike controllers. No button is locked at first. */
CRaceBikeCtrlBaseEx *CRaceBikeCtrlBase_ctor(CRaceBikeCtrlBaseEx *self) {
    self->vtable = CRaceBikeCtrlBase_vtable;
    self->disabledButtons = 0;
    return self;
}
