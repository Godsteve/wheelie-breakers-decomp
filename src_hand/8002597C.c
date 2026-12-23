#pragma cplusplus on
class Obj0 {
public:
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C(f32);
    virtual void f20();
    virtual void f24();
    virtual void f28(f32);
};
extern "C" {


/* Plays the animation again from frame 0 at normal speed. */
void Motion_Restart(Motion *self) {
    void *animation;
    void *animation2;

    animation = (void *) (self->anmObj);
    ((Obj0 *) animation)->f1C(0.0f);
    animation2 = (void *) (self->anmObj);
    ((Obj0 *) animation2)->f28(self->rate);
}
}
#pragma cplusplus reset
