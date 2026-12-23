/* game/race2/graphics_anm__8007D634.c: Anm_Restart. Belongs to game/race2/graphics_anm.c, kept apart because its declarations differ from its neighbours'. */
/* 8007D634 size 0x158 proven: frame 0 and stored rate */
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
void Anm_Restart(Anm *self);

/* Starts the animation again from frame 0 at normal speed. */
void Anm_Restart(Anm *self) {
    switch (self->kind) {
    case 0:
        ((AnmObj *) self->anmObj[0])->SetFrame(0.0f);
        ((AnmObj *) self->anmObj[0])->SetUpdateRate(self->rate);
        break;
    case 1:
        ((AnmObj *) self->anmObj[1])->SetFrame(0.0f);
        /* Bug in the original: kind 1 sets the speed of object 0, which is normally empty. */
        ((AnmObj *) self->anmObj[0])->SetUpdateRate(self->rate); /* sic: object 0, not 1 */
        break;
    case 2:
        ((AnmObj *) self->anmObj[2])->SetFrame(0.0f);
        ((AnmObj *) self->anmObj[2])->SetUpdateRate(self->rate);
        break;
    case 3:
        ((AnmObj *) self->anmObj[3])->SetFrame(0.0f);
        ((AnmObj *) self->anmObj[3])->SetUpdateRate(self->rate);
        break;
    case 4:
        ((AnmObj *) self->anmObj[4])->SetFrame(0.0f);
        ((AnmObj *) self->anmObj[4])->SetUpdateRate(self->rate);
        break;
    }
}
}
