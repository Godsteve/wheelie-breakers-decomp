/* game/race2/graphics_anm__8007D838.c: Anm_GetFrame. Belongs to game/race2/graphics_anm.c, kept apart because its declarations differ from its neighbours'. */
/* 8007D838 size 0x9C proven: AnmObj vtable+20 */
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
f32 Anm_GetFrame(Anm *self);

/* Returns the current frame of the animation, or 0 if none is loaded. */
f32 Anm_GetFrame(Anm *self) {
    switch (self->kind) {
    case 0:
        return ((AnmObj *) self->anmObj[0])->GetFrame();
    case 1:
        return ((AnmObj *) self->anmObj[1])->GetFrame();
    case 2:
        return ((AnmObj *) self->anmObj[2])->GetFrame();
    case 3:
        return ((AnmObj *) self->anmObj[3])->GetFrame();
    case 4:
        return ((AnmObj *) self->anmObj[4])->GetFrame();
    }
    return 0.0f;
}
}
