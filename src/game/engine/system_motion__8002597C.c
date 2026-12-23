/* game/engine/system_motion__8002597C.c: Motion_Restart. Belongs to game/engine/system_motion.c, kept apart because its declarations differ from its neighbours'. */
/* 8002597C size 0x58 proven: frame 0 and rate */
#include "wb/engine.h"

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
