extern void *CRaceAICtrl_vtable[];

/* Constructor of the controller for computer racers. */
CRaceAICtrl *CRaceAICtrl_ctor(CRaceAICtrl *self) {
    CRaceBikeCtrlBase_ctor((CRaceBikeCtrlBase *)self);
    self->vtable = CRaceAICtrl_vtable;
    self->lane = 0;
    self->racerNo = 0;
    return self;
}
