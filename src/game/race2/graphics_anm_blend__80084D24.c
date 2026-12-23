/* game/race2/graphics_anm_blend__80084D24.c: AnmBlend_Clear. Belongs to game/race2/graphics_anm_blend.c, kept apart because its declarations differ from its neighbours'. */
/* 80084D24 size 0xB8 proven: DetachAll, count 0 */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
/* nw4r::g3d::AnmObj, only the slot used here */
class AnmObj {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40();
    virtual void DetachAll(); /* +44 */
};
void AnmBlend_Clear(AnmBlend *self);

/* Removes all animations from the mixer. */
void AnmBlend_Clear(AnmBlend *self) {
    switch (self->kind) {
    case 0:
        ((AnmObj *) self->chr)->DetachAll();
        break;
    case 2:
        ((AnmObj *) self->texpat)->DetachAll();
        break;
    case 3:
        ((AnmObj *) self->texsrt)->DetachAll();
        break;
    case 4:
        ((AnmObj *) self->vis)->DetachAll();
        break;
    }
    self->count = 0;
}
}
