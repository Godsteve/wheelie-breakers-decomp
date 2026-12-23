/* game/race2/graphics_anm_blend.c  0x80084A64-0x80084D24. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

AnmBlend *AnmBlend_ctor(AnmBlend *self, void *model, s32 kind, s32 max);
void *AnmBlend_dtor(AnmBlend *self, s32 arg1);
void *Construct__Q34nw4r3g3d20AnmObjMatClrOverrideFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli(void *allocator, u32 *size, void **resMdl, s32 max);
void *Construct__Q34nw4r3g3d20AnmObjTexPatOverrideFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli(void *allocator, u32 *size, void **resMdl, s32 max);
void Destroy__Q34nw4r3g3d6G3dObjFv(void *arg0);
void *Memory_GetAllocator(void);
void Model_SetAnim(void *model, void *anmObj);
void __dl__FPv(s32 arg0);
void *nw4r_g3d_AnmObjChrBlend_Construct(void *allocator, u32 *size, void **resMdl, s32 max);
void *nw4r_g3d_AnmObjTexSrtOverride_Construct(void *allocator, u32 *size, void **resMdl, s32 max);

/* 80084A64 size 0x144 proven: creates blend AnmObj of the given kind with max children */
/* Constructor of an animation mixer for up to max animations of one kind: 0 joints, 2 material colours, 3
 * texture patterns, 4 texture movement. Joint animations are blended; for the other kinds the mixer only holds
 * several animations and is connected with the model at once. */
AnmBlend *AnmBlend_ctor(AnmBlend *self, void *model, s32 kind, s32 max) {
    void *resMdl;

    self->chr = NULL;
    self->unk4 = 0;
    self->texpat = NULL;
    self->texsrt = NULL;
    self->vis = NULL;
    /* The model data is needed to create the mixer. */
    resMdl = M2C_FIELD(model, void **, 8);
    switch (kind) {
    case 0: {
        void *res = resMdl;
        self->chr = nw4r_g3d_AnmObjChrBlend_Construct(Memory_GetAllocator(), NULL, &res, max);
        break;
    }
    case 2: {
        void *res = resMdl;
        self->texpat = Construct__Q34nw4r3g3d20AnmObjMatClrOverrideFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli(Memory_GetAllocator(), NULL, &res, max);
        Model_SetAnim(model, self->texpat);
        break;
    }
    case 3: {
        void *res = resMdl;
        self->texsrt = Construct__Q34nw4r3g3d20AnmObjTexPatOverrideFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdli(Memory_GetAllocator(), NULL, &res, max);
        Model_SetAnim(model, self->texsrt);
        break;
    }
    case 4: {
        void *res = resMdl;
        self->vis = nw4r_g3d_AnmObjTexSrtOverride_Construct(Memory_GetAllocator(), NULL, &res, max);
        Model_SetAnim(model, self->vis);
        break;
    }
    }
    self->kind = kind;
    self->max = max;
    self->count = 0;
    return self;
}

/* 80084BA8 size 0xA0 proven: destroys the blend AnmObj */
void *AnmBlend_dtor(AnmBlend *self, s32 arg1) {
    s32 temp_r3_2;
    void *temp_r3;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;

    if (self != NULL) {
        temp_r3 = self->chr;
        if (temp_r3 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3);
        }
        temp_r3_2 = self->unk4;
        if (temp_r3_2 != 0) {
            Destroy__Q34nw4r3g3d6G3dObjFv((void *) temp_r3_2);
        }
        temp_r3_3 = self->texpat;
        if (temp_r3_3 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3_3);
        }
        temp_r3_4 = self->texsrt;
        if (temp_r3_4 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3_4);
        }
        temp_r3_5 = self->vis;
        if (temp_r3_5 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3_5);
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 80084C48 size 0xDC proven: Attach(index, AnmObj), count+1 */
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
