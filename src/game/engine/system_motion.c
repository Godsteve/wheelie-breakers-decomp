/* game/engine/system_motion.c  0x800258D4-0x8002597C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void Destroy__Q34nw4r3g3d6G3dObjFv(void *arg0);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Motion_dtor(Motion *self, s32 arg1);
void __dl__FPv(s32 arg0);

/* 800258D4 size 0x88 proven: destroys the animation object */
void *Motion_dtor(Motion *self, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (self != NULL) {
        temp_r3 = self->anmObj;
        if (temp_r3 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3);
        }
        if (self->flags & 1) {
            temp_r3_2 = self->resFile;
            if (temp_r3_2 != NULL) {
                G3dResource_dtor((s32 *) temp_r3_2, 1);
                self->resFile = NULL;
            }
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 8002595C size 0x20 proven: AnmObj virtual 28 with rate * base rate */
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
