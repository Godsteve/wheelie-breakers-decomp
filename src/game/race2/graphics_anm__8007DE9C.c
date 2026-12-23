/* game/race2/graphics_anm__8007DE9C.c: Anm_LoadName. Belongs to game/race2/graphics_anm.c, kept apart because its declarations differ from its neighbours'. */
/* 8007DE9C size 0x4CC proven: ResFile GetResAnm* by name, switch on kind */
#include "wb/race2.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
extern "C" {
/* nw4r::g3d::AnmObj, only the slots used by the game */
struct ResMdl;
class AnmObj {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void SetFrame(f32 frame); /* +1C */
    virtual f32 GetFrame(); /* +20 */
    virtual void UpdateFrame(); /* +24 */
    virtual void SetUpdateRate(f32 rate); /* +28 */
    virtual f32 GetUpdateRate(); /* +2C */
    virtual void Bind(ResMdl resMdl); /* +30 */
    virtual void Release(); /* +34 */
    virtual void v38();
    virtual void Attach(s32 index, void *anmObj); /* +3C */
    virtual void v40();
    virtual void DetachAll(); /* +44 */
    virtual void SetWeight(s32 index, f32 weight); /* +48 */
};
/* nw4r handles: one pointer each, passed by value */
typedef struct ResMdl { void *data; } ResMdl;
typedef struct ResAnmData {
    u8 unk0[0x20];
    u16 frames20; /* 0x20 frame count of chr, vis, clr and tex srt */
    u8 unk22[2];
    u16 frames24; /* 0x24 frame count of shp */
    u8 unk26[0xA];
    u16 frames30; /* 0x30 frame count of tex pat */
} ResAnmData;
typedef struct ResAnm { ResAnmData *data; } ResAnm;
typedef struct ModelRes { u8 unk0[8]; ResMdl resMdl; } ModelRes; /* 0x8 */
typedef struct Graphics { u8 unk0[0x2C]; u8 halfRate; u8 thirdRate; } Graphics; /* frame rate switches */
extern Graphics *g_graphics;
void *Memory_GetAllocator(void);
void Model_SetAnim(ModelRes *model, void *anmObj);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
ResAnmData *G3dResource_GetResAnmChrByName(void *res, const char *name);
void *Construct__Q34nw4r3g3d12AnmObjChrResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmChrQ34nw4r3g3d6ResMdlb(void *allocator, u32 *size, ResAnm anm, ResMdl mdl, s32 hasCallback);
ResAnmData *G3dResource_GetResAnmVisByName(void *res, const char *name);
void *Construct__Q34nw4r3g3d12AnmObjVisResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmVisQ34nw4r3g3d6ResMdl(void *allocator, u32 *size, ResAnm anm, ResMdl mdl);
ResAnmData *G3dResource_GetResAnmClrByName(void *res, const char *name);
void *Construct__Q34nw4r3g3d15AnmObjMatClrResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmClrQ34nw4r3g3d6ResMdlb(void *allocator, u32 *size, ResAnm anm, ResMdl mdl, s32 hasCallback);
ResAnmData *G3dResource_GetResAnmTexPatByName(void *res, const char *name);
void *Construct__Q34nw4r3g3d15AnmObjTexPatResFP12MEMAllocatorPUlQ34nw4r3g3d12ResAnmTexPatQ34nw4r3g3d6ResMdlb(void *allocator, u32 *size, ResAnm anm, ResMdl mdl, s32 hasCallback);
ResAnmData *G3dResource_GetResAnmTexSrtByName(void *res, const char *name);
void *Construct__Q34nw4r3g3d15AnmObjTexSrtResFP12MEMAllocatorPUlQ34nw4r3g3d12ResAnmTexSrtQ34nw4r3g3d6ResMdlb(void *allocator, u32 *size, ResAnm anm, ResMdl mdl, s32 hasCallback);
/* texts of the inlined nw4r accessors, one set per class: file, format, class, function */
extern const char lbl_80267AE0[]; /* "g3d_resanmchr_ac.h" */
extern const char lbl_80267AC4[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267AB8[]; /* "ResAnmChr" */
extern const char lbl_803B1228[4]; /* "ref" */
extern const char lbl_80268674[]; /* "g3d_resanmvis_ac.h" */
extern const char lbl_80268658[]; /* "%s::%s: Object not valid." */
extern const char lbl_8026864C[]; /* "ResAnmVis" */
extern const char lbl_803B1230[4]; /* "ref" */
extern const char lbl_80267CBC[]; /* "g3d_resanmclr_ac.h" */
extern const char lbl_80267CA0[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C94[]; /* "ResAnmClr" */
extern const char lbl_803B122C[4]; /* "ref" */
extern const char lbl_80268634[]; /* "g3d_resanmtexpat_ac.h" */
extern const char lbl_80268618[]; /* "%s::%s: Object not valid." */
extern const char lbl_80268608[]; /* "ResAnmTexPat" */
extern const char lbl_803B1234[4]; /* "ref" */
extern const char lbl_802685F0[]; /* "g3d_resanmtexsrt_ac.h" */
extern const char lbl_802685D4[]; /* "%s::%s: Object not valid." */
extern const char lbl_802685C4[]; /* "ResAnmTexSrt" */
extern const char lbl_803B1238[4]; /* "ref" */
void Anm_LoadName(Anm *self, ModelRes *model, const char *name, s32 attach);

/* Loads one animation of the chosen kind by its name and binds it to a model. If it is missing, kind becomes -1
 * and the object does nothing. With attach it is connected with the model at once. */
void Anm_LoadName(Anm *self, ModelRes *model, const char *name, s32 attach) {
    ResAnm anm;
    ResMdl mdl = model->resMdl;

    switch (self->kind) {
    /* Kind 0: joints. The other kinds follow the same steps. */
    case 0:
        anm.data = G3dResource_GetResAnmChrByName(self->res, name);
        if (anm.data != NULL) {
            self->anmObj[0] = Construct__Q34nw4r3g3d12AnmObjChrResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmChrQ34nw4r3g3d6ResMdlb(Memory_GetAllocator(), NULL, anm, mdl, 0);
            /* Match the animation with the parts of the model. */
            ((AnmObj *) self->anmObj[0])->Bind(mdl);
            if (attach) {
                Model_SetAnim(model, self->anmObj[0]);
            }
            /* Check from the graphics library; it can never fail here. */
            if (anm.data == NULL) {
                Panic__Q24nw4r2dbFPCciPCce(lbl_80267AE0, 0x27, lbl_80267AC4, lbl_80267AB8, lbl_803B1228);
            }
            self->maxFrame = anm.data->frames20;
        } else {
            self->kind = -1;
        }
        break;
    /* Kind 1: visibility. */
    case 1:
        anm.data = G3dResource_GetResAnmVisByName(self->res, name);
        if (anm.data != NULL) {
            self->anmObj[1] = Construct__Q34nw4r3g3d12AnmObjVisResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmVisQ34nw4r3g3d6ResMdl(Memory_GetAllocator(), NULL, anm, mdl);
            ((AnmObj *) self->anmObj[1])->Bind(mdl);
            if (attach) {
                Model_SetAnim(model, self->anmObj[1]);
            }
            if (anm.data == NULL) {
                Panic__Q24nw4r2dbFPCciPCce(lbl_80268674, 0x27, lbl_80268658, lbl_8026864C, lbl_803B1230);
            }
            self->maxFrame = anm.data->frames20;
        } else {
            self->kind = -1;
        }
        break;
    /* Kind 2: material colours. */
    case 2:
        anm.data = G3dResource_GetResAnmClrByName(self->res, name);
        if (anm.data != NULL) {
            self->anmObj[2] = Construct__Q34nw4r3g3d15AnmObjMatClrResFP12MEMAllocatorPUlQ34nw4r3g3d9ResAnmClrQ34nw4r3g3d6ResMdlb(Memory_GetAllocator(), NULL, anm, mdl, 0);
            ((AnmObj *) self->anmObj[2])->Bind(mdl);
            if (attach) {
                Model_SetAnim(model, self->anmObj[2]);
            }
            if (anm.data == NULL) {
                Panic__Q24nw4r2dbFPCciPCce(lbl_80267CBC, 0x27, lbl_80267CA0, lbl_80267C94, lbl_803B122C);
            }
            self->maxFrame = anm.data->frames20;
        } else {
            self->kind = -1;
        }
        break;
    /* Kind 3: texture patterns. Here the frame count is at another place in the file. */
    case 3:
        anm.data = G3dResource_GetResAnmTexPatByName(self->res, name);
        if (anm.data != NULL) {
            self->anmObj[3] = Construct__Q34nw4r3g3d15AnmObjTexPatResFP12MEMAllocatorPUlQ34nw4r3g3d12ResAnmTexPatQ34nw4r3g3d6ResMdlb(Memory_GetAllocator(), NULL, anm, mdl, 0);
            ((AnmObj *) self->anmObj[3])->Bind(mdl);
            if (attach) {
                Model_SetAnim(model, self->anmObj[3]);
            }
            if (anm.data == NULL) {
                Panic__Q24nw4r2dbFPCciPCce(lbl_80268634, 0x5C, lbl_80268618, lbl_80268608, lbl_803B1234);
            }
            self->maxFrame = anm.data->frames30;
        } else {
            self->kind = -1;
        }
        break;
    /* Kind 4: movement, turning and size of textures. */
    case 4:
        anm.data = G3dResource_GetResAnmTexSrtByName(self->res, name);
        if (anm.data != NULL) {
            self->anmObj[4] = Construct__Q34nw4r3g3d15AnmObjTexSrtResFP12MEMAllocatorPUlQ34nw4r3g3d12ResAnmTexSrtQ34nw4r3g3d6ResMdlb(Memory_GetAllocator(), NULL, anm, mdl, 0);
            ((AnmObj *) self->anmObj[4])->Bind(mdl);
            if (attach) {
                Model_SetAnim(model, self->anmObj[4]);
            }
            if (anm.data == NULL) {
                Panic__Q24nw4r2dbFPCciPCce(lbl_802685F0, 0x26, lbl_802685D4, lbl_802685C4, lbl_803B1238);
            }
            self->maxFrame = anm.data->frames20;
        } else {
            self->kind = -1;
        }
        break;
    }
    {
        /* When the game draws only every 2nd or 3rd frame, animations run 2 or 3 times as fast. */
        s32 halfRate = g_graphics->halfRate;
        s32 thirdRate = g_graphics->thirdRate;

        self->rate = 1.0f;
        if (halfRate) {
            self->rate = 2.0f;
        }
        if (thirdRate) {
            self->rate = 3.0f;
        }
    }
    {
        /* Set the normal speed. */
        f32 rate = 1.0f;
        f32 updateRate = rate * self->rate;

        switch (self->kind) {
        case 0:
            ((AnmObj *) self->anmObj[0])->SetUpdateRate(updateRate);
            break;
        case 1:
            ((AnmObj *) self->anmObj[1])->SetUpdateRate(updateRate);
            break;
        case 2:
            ((AnmObj *) self->anmObj[2])->SetUpdateRate(updateRate);
            break;
        case 3:
            ((AnmObj *) self->anmObj[3])->SetUpdateRate(updateRate);
            break;
        case 4:
            ((AnmObj *) self->anmObj[4])->SetUpdateRate(updateRate);
            break;
        }
    }
}
}
#pragma cplusplus reset
