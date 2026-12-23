#pragma cplusplus on
class Obj0 {
public:
    virtual void f08();
};
extern "C" {


/* Resets all six cameras, ends looking back and drops a requested camera change. */
void RaceCamera_Reset(RaceCamera *self) {
    void *behindCam;
    void *roundCam;
    void *replayCam;
    void *summonCam;
    void *courseCam;
    void *backCam;

    behindCam = (void *) (self->behind);
    ((Obj0 *) behindCam)->f08();
    roundCam = (void *) (self->round);
    ((Obj0 *) roundCam)->f08();
    replayCam = (void *) (self->replay);
    ((Obj0 *) replayCam)->f08();
    summonCam = (void *) (self->summon);
    ((Obj0 *) summonCam)->f08();
    courseCam = (void *) (self->course);
    ((Obj0 *) courseCam)->f08();
    backCam = (void *) (self->back);
    ((Obj0 *) backCam)->f08();
    self->lookBack = 0;
    self->requestedMode = -1;
}
}
#pragma cplusplus reset
