/* game/engine/system_model.c  0x800246C0-0x80024CC0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void *Construct__Q34nw4r3g3d6ScnMdlFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdlUli(void *allocator, void *outSize, void **resMdl, u32 option, s32 viewCount);
void Destroy__Q34nw4r3g3d6G3dObjFv(void *arg0);
void *G3dResource_GetResMdlByIndex(void *resource, s32 index);
void *G3dResource_GetResMdlByName(void *resource, char *name);
void *G3dResource_GetResTexByIndex(void *resource, s32 index);
s32 G3dResource_GetResTexNumEntries(void *resource);
s32 G3dResource_IsValid(void *resource);
void *G3dResource_ctor(void *self, void *file);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void *Memory_GetAllocator(void);
void Model_BindAllTextures(Model *self, void *resource);
void Model_BindTexture(s32 arg0, s32 *arg1);
s32 Model_GetResFile(s32 *arg0);
Model *Model_ctorFile(Model *self, void *file, s32 index);
Model *Model_ctorFileByName(Model *self, void *file, char *name);
Model *Model_ctorRes(Model *self, void *resource, s32 index);
Model *Model_ctorResByName(Model *self, void *resource, char *name);
void *Model_dtor(Model *self, s32 arg1);
void __dl__FPv(s32 arg0);
M2C_UNK nw4r_g3d_ResMdl_BindTexture(s32, s32 *);
void *operator_new(u32 size, s32 heap);

/* 800246C0 size 0x10C proven: resource file and index, g3d ScnMdl construct */
/* Creates a model from a loaded file, choosing the model inside it by number. It makes its own resource object
 * and owns it (flag 1). When the file is not valid, scnMdl is NULL. */
Model *Model_ctorFile(Model *self, void *file, s32 index) {
    Vec3f scale;
    Vec3f rot;
    Vec3f pos;
    void *resMdl;
    void *resource;

    self->resMdl = NULL;
    resource = operator_new(4, 0);
    if (resource != NULL) {
        resource = G3dResource_ctor(resource, file);
    }
    self->resFile = resource;
    if (G3dResource_IsValid(resource)) {
        self->resMdl = G3dResource_GetResMdlByIndex(self->resFile, index);
        resMdl = self->resMdl;
        /* Create the g3d scene object for up to 4 views. */
        self->scnMdl = Construct__Q34nw4r3g3d6ScnMdlFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdlUli(Memory_GetAllocator(), NULL, &resMdl, 0x18C, 4);
    } else {
        self->scnMdl = NULL;
    }
    self->flags = 1;
    /* Start at the origin, no rotation, scale 1. */
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    self->rot.x = rot.x;
    self->rot.y = rot.y;
    self->rot.z = rot.z;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
    return self;
}

/* 800247CC size 0xE4 proven: from an already bound resource */
/* Creates a model from a resource that already exists, choosing the model by number. The resource is shared, so
 * the owner flag is not set. */
Model *Model_ctorRes(Model *self, void *resource, s32 index) {
    Vec3f scale;
    Vec3f rot;
    Vec3f pos;
    void *resMdl;

    self->resMdl = NULL;
    self->resFile = resource;
    if (G3dResource_IsValid(resource)) {
        resMdl = self->resMdl = G3dResource_GetResMdlByIndex(self->resFile, index);
        /* Create the g3d scene object for up to 4 views. */
        self->scnMdl = Construct__Q34nw4r3g3d6ScnMdlFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdlUli(Memory_GetAllocator(), NULL, &resMdl, 0x18C, 4);
    } else {
        self->scnMdl = NULL;
    }
    /* Start at the origin, no rotation, scale 1. */
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    self->rot.x = rot.x;
    self->rot.y = rot.y;
    self->rot.z = rot.z;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
    return self;
}

/* 800248B0 size 0x12C likely: resource file and model name | live: not reached */
/* Creates a model from a loaded file, choosing the model inside it by name. It makes its own resource object
 * and owns it (flag 1). */
Model *Model_ctorFileByName(Model *self, void *file, char *name) {
    Vec3f scale;
    Vec3f rot;
    Vec3f pos;
    void *resMdl;
    void *resource;

    self->resMdl = NULL;
    resource = operator_new(4, 0);
    if (resource != NULL) {
        resource = G3dResource_ctor(resource, file);
    }
    self->resFile = resource;
    if (G3dResource_IsValid(resource)) {
        self->resMdl = G3dResource_GetResMdlByName(self->resFile, name);
        if (self->resMdl != NULL) {
            resMdl = self->resMdl;
            self->scnMdl = Construct__Q34nw4r3g3d6ScnMdlFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdlUli(Memory_GetAllocator(), NULL, &resMdl, 0x18C, 4);
        } else {
            self->scnMdl = NULL;
            /* Marks "name not found". This is lost, because flags is set to 1 further down. */
            self->flags |= 0x10000000;
        }
    } else {
        self->scnMdl = NULL;
    }
    /* 1 = owns the resource object. */
    self->flags = 1;
    /* Start at the origin, no rotation, scale 1. */
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    self->rot.x = rot.x;
    self->rot.y = rot.y;
    self->rot.z = rot.z;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
    return self;
}

/* 800249DC size 0x100 likely: bound resource and model name | live: not reached */
/* Creates a model from a resource that already exists, choosing the model by name. The resource is shared, so
 * the owner flag is not set. */
Model *Model_ctorResByName(Model *self, void *resource, char *name) {
    Vec3f scale;
    Vec3f rot;
    Vec3f pos;
    void *resMdl;

    self->resMdl = NULL;
    self->resFile = resource;
    if (G3dResource_IsValid(resource)) {
        self->resMdl = G3dResource_GetResMdlByName(self->resFile, name);
        if (self->resMdl != NULL) {
            resMdl = self->resMdl;
            self->scnMdl = Construct__Q34nw4r3g3d6ScnMdlFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdlUli(Memory_GetAllocator(), NULL, &resMdl, 0x18C, 4);
        } else {
            self->scnMdl = NULL;
            /* Marks "name not found". */
            self->flags |= 0x10000000;
        }
    } else {
        self->scnMdl = NULL;
    }
    /* Start at the origin, no rotation, scale 1. */
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    self->rot.x = rot.x;
    self->rot.y = rot.y;
    self->rot.z = rot.z;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
    return self;
}

/* 80024ADC size 0x88 proven: destroys the scene object and an owned resource */
void *Model_dtor(Model *self, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;

    if (self != NULL) {
        temp_r3 = self->scnMdl;
        if (temp_r3 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3);
        }
        if (self->flags & 1) {
            temp_r3_2 = self->resFile;
            if (temp_r3_2 != NULL) {
                G3dResource_dtor((s32 *) temp_r3_2, 1);
                self->resFile = NULL;
            }
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 80024B64 size 0x8 proven: returns the resource wrapper at 0 */
s32 Model_GetResFile(s32 *arg0) {
    return *arg0;
}

/* 80024B6C size 0x18 proven: ScnMdl virtual 34 with animation object, 144 callers */
#pragma cplusplus on
class ScnObj {
public:
    virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30();
    virtual int SetAnmObj(void *anim, int kind); /* 0x34 */
};

/* Attaches an animation to the model. The 6 leaves the kind of animation open, so the library finds it out
 * itself. */
extern "C" void Model_SetAnim(Model *self, void *anim) {
    ((ScnObj *)self->scnMdl)->SetAnmObj(anim, 6);
}
#pragma cplusplus reset

/* 80024B84 size 0x14 tested: ScnMdl virtual 38, the slot after SetAnmObj | live: on the rider: arms spread (rest pose); Model_SetAnim brings the pose back */
#pragma cplusplus on
class Obj0 {
public:
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38(void *anim);
};
extern "C" {


/* Detaches an animation from the model. */
void Model_RemoveAnim(Model *self, void *anim) {
    void *sceneModel;

    sceneModel = (void *) (self->scnMdl);
    ((Obj0 *) sceneModel)->f38(anim);
}
}
#pragma cplusplus reset

/* 80024B98 size 0x78 tested: table 802437B0 to ScnMdl virtual 3C | live: kind 0 on the rider: rest pose with spread arms */
/* wb-in-file: only the same behind its real neighbours */
#pragma cplusplus on
class ScnMdl {
public:
    virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30();
    virtual int SetAnmObj(void *anim, int kind); /* 0x34 */
    virtual int RemoveAnmObj(void *anim);        /* 0x38 */
    virtual int RemoveAnmObj(int type);          /* 0x3C */
};

/* takes the animation of one kind off the model; the kinds are the library's animation types in the same order */
extern "C" void Model_RemoveAnimByKind(Model *self, s32 kind) {
    const s32 types[7] = {0, 1, 2, 3, 4, 5, 6};

    ((ScnMdl *)self->scnMdl)->RemoveAnmObj(types[kind]);
}
#pragma cplusplus reset

/* 80024C10 size 0x30 proven: binds resource references */
void Model_BindTexture(s32 arg0, s32 *arg1) {
    s32 sp8;

    sp8 = *arg1;
    nw4r_g3d_ResMdl_BindTexture(arg0 + 8, &sp8);
}

/* 80024C40 size 0x80 likely: binds all models of a file | live: ran only where expected */
#define nw4r_g3d_ResMdl_BindTexture ((void (*)(void **resMdl, void **resTex))nw4r_g3d_ResMdl_BindTexture)
/* Connects every texture of a resource with the model, so models can use textures from another file. */
void Model_BindAllTextures(Model *self, void *resource) {
    s32 count = G3dResource_GetResTexNumEntries(resource);
    s32 i;

    for (i = 0; i < count; i++) {
        void *texture = G3dResource_GetResTexByIndex(resource, i);

        nw4r_g3d_ResMdl_BindTexture(&self->resMdl, &texture);
    }
}
#undef nw4r_g3d_ResMdl_BindTexture
