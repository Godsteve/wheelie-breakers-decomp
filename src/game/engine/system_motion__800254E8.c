/* game/engine/system_motion__800254E8.c: Motion_ctorFile. Belongs to game/engine/system_motion.c, kept apart because its declarations differ from its neighbours'. */
/* 800254E8 size 0x160 proven: character animation from a file, bound to a model */
#include "wb/engine.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
extern "C" {
/* nw4r handles: one pointer each, passed by value */
struct ResMdl { void *data; };
struct ResAnmData {
    u8 unk0[0x20];
    u16 frameCount; /* 0x20 */
};
struct ResAnm { ResAnmData *data; };
/* nw4r::g3d::AnmObj, only the slots used by the game */
class AnmObj {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void SetFrame(f32 frame); /* +1C */
    virtual f32 GetFrame(); /* +20 */
    virtual void UpdateFrame(); /* +24 */
    virtual void SetUpdateRate(f32 rate); /* +28 */
    virtual f32 GetUpdateRate(); /* +2C */
    virtual void Bind(ResMdl resMdl); /* +30 */
};
struct ModelRes { u8 unk0[8]; ResMdl resMdl; };
struct MotionView {
    void *resource; /* 0x00 */
    AnmObj *anmObj; /* 0x04 */
    u32 flags; /* 0x08, 1 owns the resource, 0x10000000 not found */
    s32 frameCount; /* 0x0C */
    f32 rate; /* 0x10, frames of the animation per frame of the game */
};
struct Graphics { u8 unk0[0x2C]; u8 halfRate; u8 thirdRate; }; /* frame rate switches */
extern Graphics *g_graphics;
void *operator_new(u32 size, s32 heap);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_dtor(void *self, s16 inCharge);
s32 G3dResource_IsValid(void *resource);
ResAnmData *G3dResource_GetResAnmChrByIndex(void *resource, s32 index);
ResAnmData *G3dResource_GetResAnmChrByName(void *resource, const char *name);
void *Memory_GetAllocator(void);
void Model_SetAnim(ModelRes *model, void *anmObj);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
AnmObj *Construct__Q34nw4r3g3d12AnmObjChrResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmChrQ34nw4r3g3d6ResMdlb(void *allocator, u32 *size, ResAnm anm, ResMdl mdl, s32 hasCallback);
/* texts of the inlined nw4r accessor: file, format, class, function */
extern const char lbl_80267AE0[]; /* "g3d_resanmchr_ac.h" */
extern const char lbl_80267AC4[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267AB8[]; /* "ResAnmChr" */
extern const char lbl_803B1188[4]; 

/* the animations are made for 60 frames per second */
static inline void Motion_SetBaseRate(MotionView *self, s32 halfRate, s32 thirdRate) {
    self->rate = 1.0f;
    if (halfRate) {
        self->rate = 2.0f;
    }
    if (thirdRate) {
        self->rate = 3.0f;
    }
    self->anmObj->SetUpdateRate(self->rate);
}
static inline void Motion_InitRate(MotionView *self) {
    Motion_SetBaseRate(self, g_graphics->halfRate, g_graphics->thirdRate);
}

/* Creates a character animation from a loaded file, found by name. It owns its resource object (flag 1). With
 * attach set it is put on the model at once. */
MotionView *Motion_ctorFile(MotionView *self, void *file, ModelRes *model, const char *name, s32 attach) {
    void *resource = operator_new(4, 0);

    if (resource != NULL) {
        resource = G3dResource_ctor(resource, file);
    }
    self->resource = resource;
    if (G3dResource_IsValid(resource)) {
        ResAnm anm;
        ResMdl mdl;

        anm.data = G3dResource_GetResAnmChrByName(self->resource, name);
        if (anm.data == NULL) {
            /* No animation of that name: mark it as not found and give the resource back. */
            self->flags = 0x10000000;
            self->anmObj = NULL;
            if (self->resource != NULL) {
                G3dResource_dtor(self->resource, 1);
                self->resource = NULL;
            }
            return self;
        }
        mdl = model->resMdl;
        self->anmObj = Construct__Q34nw4r3g3d12AnmObjChrResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmChrQ34nw4r3g3d6ResMdlb(Memory_GetAllocator(), NULL, anm, mdl, 0);
        /* Match the animation with the bones of the model. */
        self->anmObj->Bind(mdl);
        if (attach) {
            Model_SetAnim(model, self->anmObj);
        }
        /* Set the playing speed that fits the frame rate of the game. */
        Motion_InitRate(self);
    }
    self->flags = 1;
    return self;
}
}
#pragma cplusplus reset
