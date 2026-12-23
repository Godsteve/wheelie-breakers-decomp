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
s32 AnmBlend_Add(AnmBlend *self, void *anmObj);

/* returns the new number of animations */
s32 AnmBlend_Add(AnmBlend *self, void *anmObj) {
    switch (self->kind) {
    case 0:
        ((AnmObj *) self->chr)->Attach(self->count, anmObj);
        break;
    case 2:
        ((AnmObj *) self->texpat)->Attach(self->count, anmObj);
        break;
    case 3:
        ((AnmObj *) self->texsrt)->Attach(self->count, anmObj);
        break;
    case 4:
        ((AnmObj *) self->vis)->Attach(self->count, anmObj);
        break;
    }
    return ++self->count;
}
}
