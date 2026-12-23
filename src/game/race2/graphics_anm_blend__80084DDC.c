/* game/race2/graphics_anm_blend__80084DDC.c: AnmBlend_SetWeight. Belongs to game/race2/graphics_anm_blend.c, kept apart because its declarations differ from its neighbours'. */
/* 80084DDC size 0x24 proven: AnmObj vtable+48 */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
/* nw4r::g3d::AnmObj, only the slots used by the game */
class AnmObj {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void SetFrame(f32 frame); /* +1C */
    virtual f32 GetFrame(); /* +20 */
    virtual void UpdateFrame(); /* +24 */
    virtual void SetUpdateRate(f32 rate); /* +28 */
    virtual f32 GetUpdateRate(); /* +2C */
    virtual void Bind(void *resMdl); /* +30 */
    virtual void Release(); /* +34 */
    virtual void v38();
    virtual void Attach(s32 index, void *anmObj); /* +3C */
    virtual void v40();
    virtual void DetachAll(); /* +44 */
    virtual void SetWeight(s32 index, f32 weight); /* +48 */
};
void AnmBlend_SetWeight(AnmBlend *self, s32 index, f32 weight);

/* Sets how strongly one animation counts in the mix. Only joint animations (kind 0) have weights. */
void AnmBlend_SetWeight(AnmBlend *self, s32 index, f32 weight) {
    switch (self->kind) {
    case 0:
        ((AnmObj *) self->chr)->SetWeight(index, weight);
        break;
    }
}
}
