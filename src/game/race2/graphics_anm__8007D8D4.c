/* game/race2/graphics_anm__8007D8D4.c: Anm_IsEnd. Belongs to game/race2/graphics_anm.c, kept apart because its declarations differ from its neighbours'. */
/* 8007D8D4 size 0xFC proven: frame compared with max frame +20 */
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
s32 Anm_IsEnd(Anm *self);

/* Returns 1 when the animation has reached its last frame. If no animation is loaded, frame is never set and
 * the answer is not reliable. */
s32 Anm_IsEnd(Anm *self) {
    f32 frame;

    switch (self->kind) {
    case 0:
        frame = ((AnmObj *) self->anmObj[0])->GetFrame();
        break;
    case 1:
        frame = ((AnmObj *) self->anmObj[1])->GetFrame();
        break;
    case 2:
        frame = ((AnmObj *) self->anmObj[2])->GetFrame();
        break;
    case 3:
        frame = ((AnmObj *) self->anmObj[3])->GetFrame();
        break;
    case 4:
        frame = ((AnmObj *) self->anmObj[4])->GetFrame();
        break;
    }
    return frame >= (f32) self->maxFrame;
}
}
