extern s32 CRaceTutorialCtrl_vtable[];
void *CRaceBikeCtrlBase_ctor(void *self);

/* Constructor of the controller that drives the other bike in the tutorial. It is the plain bike controller
 * with its own function table. */
CRaceTutorialCtrl *CRaceTutorialCtrl_ctor(CRaceTutorialCtrl *self) {
    CRaceBikeCtrlBase_ctor(self);
    self->vtable = CRaceTutorialCtrl_vtable;
    return self;
}
