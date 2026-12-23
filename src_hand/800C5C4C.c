#pragma cplusplus on

class RaceBikeCtrlBase {
public:
    virtual void reset();
};

/* Calls the virtual reset function of a bike controller. */
extern "C" void CRaceBikeCtrlBase_CallReset(RaceBikeCtrlBase *self) {
    self->reset();
}
#pragma cplusplus reset
