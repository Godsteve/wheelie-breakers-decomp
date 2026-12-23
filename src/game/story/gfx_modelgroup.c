/* game/story/gfx_modelgroup.c  0x800A9930-0x800A9D4C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *Construct__Q34nw4r3g3d6ScnLODFP12MEMAllocatorPUlUlPFPQ34nw4r3g3d6ScnLOD_i(void *allocator, u32 *size, s32 maxCount, void *lodFunc);
void Destroy__Q34nw4r3g3d6G3dObjFv(void *arg0);
void *Memory_GetAllocator(void);
void ModelGroup_BlendColor(ModelGroup *self, s32 r, s32 g, s32 b);
void ModelGroup_ClearOutlineIds(ModelGroup *self);
s32 ModelGroup_DefaultLODFunc(void);
void ModelGroup_Draw(void *arg0, s32 arg1);
void ModelGroup_ResetMaterials(ModelGroup *self);
void ModelGroup_SetAlpha(ModelGroup *self, u8 alpha);
void ModelGroup_SetColor(ModelGroup *self, s32 r, s32 g, s32 b);
void ModelGroup_SetLODFunc(void *arg0);
s32 ModelGroup_SetOutlineIds(ModelGroup *self, s32 id);
ModelGroup *ModelGroup_ctor(ModelGroup *self, s32 maxCount);
void *ModelGroup_dtor(ModelGroup *self, s32 arg1);
void Model_BlendColor(void *model, s32 r, s32 g, s32 b);
void Model_ClearOutlineIds(void *model);
void Model_ResetMaterials(void *model);
void Model_SetAlpha(void *model, u8 alpha);
void Model_SetColor(void *model, s32 r, s32 g, s32 b);
s32 Model_SetOutlineIds(void *model, s32 id);
M2C_UNK SceneLayer_AddObject(s32, s32);
M2C_UNK SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(s32, M2C_UNK);
void __dl__FPv(s32 arg0);
M2C_UNK nw4r_g3d_ScnLOD_SetLODFunc(s32);
void operator_delete_array(s32 arg0);
void *operator_new_array(u32 size, s32 heap);

/* 800A9930 size 0x8 proven: returns 0 */
s32 ModelGroup_DefaultLODFunc(void) {
    return 0;
}

/* 800A9938 size 0x70 tested: array of max models plus a g3d group | live: fresh memory: count 0, max 2 and group pointer set */
#define ModelGroup_DefaultLODFunc ((void (*)(void))ModelGroup_DefaultLODFunc)
/* Constructor of a model group: a level-of-detail group of the 3D library. Only one of its models is drawn at a
 * time; a function chooses which. The function set here always chooses the first model. maxCount is the largest
 * number of models it can hold. */
ModelGroup *ModelGroup_ctor(ModelGroup *self, s32 maxCount) {
    /* The group object of the library, with room for maxCount scene objects. */
    self->group = Construct__Q34nw4r3g3d6ScnLODFP12MEMAllocatorPUlUlPFPQ34nw4r3g3d6ScnLOD_i(Memory_GetAllocator(), NULL, maxCount, ModelGroup_DefaultLODFunc);
    self->maxCount = maxCount;
    self->count = 0;
    /* A list of our own keeps the models themselves. */
    self->models = operator_new_array(maxCount * sizeof(void *), 1);
    return self;
}
#undef ModelGroup_DefaultLODFunc

/* 800A99A8 size 0x78 tested: frees array and group | live: leaving the race: 27 deletes for 27 created */
void *ModelGroup_dtor(ModelGroup *self, s32 arg1) {
    void **temp_r3_2;
    void *temp_r3;

    if (self != NULL) {
        temp_r3 = self->group;
        if (temp_r3 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3);
        }
        temp_r3_2 = self->models;
        if (temp_r3_2 != NULL) {
            operator_delete_array((s32) temp_r3_2);
            self->models = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 800A9A20 size 0x4C proven: appends if count < max, inserts the scene object at the end of the group */
#pragma cplusplus on

typedef struct ModelObj {
    void *unk0;
    void *scnObj; /* 0x4 */
} ModelObj;

class ScnGroup {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30();
    virtual void insert(s32 index, void *obj); /* 0x34 */
    u8 unk4[0xE0];
    s32 objCount; /* 0xE4 */
};

/* Appends a model to the list and to the group of the 3D library. Nothing happens when the group is full. */
extern "C" void ModelGroup_Add(ModelGroup *self, ModelObj *model) {
    if (self->count < self->maxCount) {
        self->models[self->count++] = model;
        /* Insert it behind the last object of the library group. */
        ((ScnGroup *)self->group)->insert(((ScnGroup *)self->group)->objCount, model->scnObj);
    }
}
#pragma cplusplus reset

/* 800A9A6C size 0x8 guess: forwards the group to 80240368 | live: ran only where expected */
void ModelGroup_SetLODFunc(void *arg0) {
    nw4r_g3d_ScnLOD_SetLODFunc(M2C_FIELD(arg0, s32 *, 4));
}

/* 800A9A74 size 0x4C tested: 80239110 and 8001C0A8 on the group | live: off: player bike and rider vanish */
void ModelGroup_Draw(void *arg0, s32 arg1) {
    SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(M2C_FIELD(arg0, s32 *, 4), 0);
    SceneLayer_AddObject(arg1, M2C_FIELD(arg0, s32 *, 4));
}

/* 800A9AC0 size 0x78 tested: calls 80024DD8 on every model | live: racer +5C8 = 1: black outline comes back; off: it does not */
/* Gives the models of the group outline ids, starting at id. Every model gets the same start id; the return
 * value is the one from the last model, or id for an empty group. */
s32 ModelGroup_SetOutlineIds(ModelGroup *self, s32 id) {
    s32 result = id;
    s32 i;

    for (i = 0; i < self->count; i++) {
        result = Model_SetOutlineIds(self->models[i], id);
    }
    return result;
}

/* 800A9B38 size 0x64 tested: calls 80024E8C on every model | live: retire step forced: black outline vanishes; off: it stays */
/* Takes the outline ids away from all models of the group, so they are drawn without the black outline. */
void ModelGroup_ClearOutlineIds(ModelGroup *self) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        Model_ClearOutlineIds(self->models[i]);
    }
}

/* 800A9B9C size 0x74 tested: 80024FF0 on every model | live: retire step forced on the player: bike fades out; off: fade stands still */
/* Sets the same transparency for all models of the group. */
void ModelGroup_SetAlpha(ModelGroup *self, u8 alpha) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        Model_SetAlpha(self->models[i], alpha);
    }
}

/* 800A9C10 size 0x6C tested: calls 80025198 on every model | live: stage colour table made red: bikes turn red; off: not */
/* Sets the same colour for all models of the group. */
void ModelGroup_SetColor(ModelGroup *self, s32 r, s32 g, s32 b) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        Model_SetColor(self->models[i], r, g, b);
    }
}

/* 800A9C7C size 0x6C tested: calls 80025250 on every model | live: colour table made blue with SetColor off: riders in blend mode turn blue only while this is on */
/* Blends the given colour into all models of the group. */
void ModelGroup_BlendColor(ModelGroup *self, s32 r, s32 g, s32 b) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        Model_BlendColor(self->models[i], r, g, b);
    }
}

/* 800A9CE8 size 0x64 tested: calls 8002534C on every model | live: faded player, race restarted: bike solid again; off: it stays transparent */
/* Restores the original materials of all models, which undoes the changes of colour and transparency. */
void ModelGroup_ResetMaterials(ModelGroup *self) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        Model_ResetMaterials(self->models[i]);
    }
}
