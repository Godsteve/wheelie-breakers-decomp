#pragma cplusplus on
class Obj0 {
public:
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28(Motion *, f32);
};
extern "C" {


/* Sets the playing speed of the animation. factor 1 is the normal speed; it is multiplied by the rate that fits
 * the frame rate of the game. */
void Motion_SetRate(Motion *self, f32 factor) {
    void *animation;

    animation = (void *) (self->anmObj);
    ((Obj0 *) animation)->f28((Motion *) self, factor * self->rate);
}
}
#pragma cplusplus reset
