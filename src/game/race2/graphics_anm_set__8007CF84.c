/* game/race2/graphics_anm_set__8007CF84.c: AnmSet_IsEnd. Belongs to game/race2/graphics_anm_set.c, kept apart because its declarations differ from its neighbours'. */
/* 8007CF84 size 0x1EC proven: compares frame with max frame +20 */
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
s32 AnmSet_IsEnd(AnmSet *self);

/* Returns 1 as soon as one of the animations has reached the length of the longest one. */
s32 AnmSet_IsEnd(AnmSet *self) {
    if (self->anmObj[0] != NULL && ((AnmObj *) self->anmObj[0])->GetFrame() >= (f32) self->maxFrame) {
        return 1;
    }
    if (self->anmObj[1] != NULL && ((AnmObj *) self->anmObj[1])->GetFrame() >= (f32) self->maxFrame) {
        return 1;
    }
    if (self->anmObj[2] != NULL && ((AnmObj *) self->anmObj[2])->GetFrame() >= (f32) self->maxFrame) {
        return 1;
    }
    if (self->anmObj[3] != NULL && ((AnmObj *) self->anmObj[3])->GetFrame() >= (f32) self->maxFrame) {
        return 1;
    }
    if (self->anmObj[4] != NULL && ((AnmObj *) self->anmObj[4])->GetFrame() >= (f32) self->maxFrame) {
        return 1;
    }
    if (self->anmObj[5] != NULL && ((AnmObj *) self->anmObj[5])->GetFrame() >= (f32) self->maxFrame) {
        return 1;
    }
    return 0;
}
}
