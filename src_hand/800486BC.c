extern void *CRacePlayerCtrl_vtable[];

/* Constructor of the controller for human players. */
CRacePlayerCtrl *CRacePlayerCtrl_ctor(CRacePlayerCtrl *self) {
    CRaceBikeCtrlBase_ctor((CRaceBikeCtrlBase *)self);
    self->vtable = CRacePlayerCtrl_vtable;
    return self;
}
