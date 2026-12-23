#pragma cplusplus on
class Obj0 {
public:
    virtual void f08();
};
extern "C" {
void CRaceCameraSummon_SetType(void *camera);

/* Prepares the summon camera: sets its type (kept between 0 and 31) and resets it. The type is still in a
 * register and is not visible here. */
void RaceCamera_StartSummon(RaceCamera *self) {
    void *summonCam;

    CRaceCameraSummon_SetType((void *) self->summon);
    summonCam = (void *) (self->summon);
    ((Obj0 *) summonCam)->f08();
}
}
#pragma cplusplus reset
