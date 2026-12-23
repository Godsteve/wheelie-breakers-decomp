/* game/menu/title_opening__800EC7B4.c: COpening_SetupCut. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800EC7B4 size 0x5CC proven: creates models, anims, effects of cut a1 */
#include "wb/menu.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
/* nw4r::g3d::ResMdlData */
typedef struct ResMdlData {
    /* 0x00 */ u8 unk0[0x48];
    /* 0x48 */ s32 toName;          /* relative to the model */
} ResMdlData;

typedef struct ResNodeData {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ u32 id;
    /* 0x10 */ u8 unk10[0x50];
    /* 0x60 */ s32 toChild;
} ResNodeData;

typedef ResMdlData *ResMdl;
typedef ResNodeData *ResNode;

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267BC0[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267BE0[]; /* "g3d_resmdl_ac.h" */
extern const char lbl_80267BF0[]; /* "NW4R:Failed assertion !((u32)p & 0x3)" */
extern const char lbl_80267C18[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C60[]; /* "NW4R:Failed assertion IsValid()" */
extern const char lbl_80267C80[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80268274[]; /* "%s::%s: Object not valid." */
extern const char lbl_80268290[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11A4[8]; /* "ResMdl" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B160C[4]; /* "ref" */
extern const char lbl_803B1610[4]; /* "ref" */
extern const char lbl_80259000[]; /* the string constants of this file */

static inline const char *ResMdl_GetName(ResMdl *self) {
    ResMdlData *data;

    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267BE0, 0x72, lbl_80267BC0, lbl_803B11A4, lbl_803B1610);
    }
    data = *self;
    if (data->toName != 0) {
        return (const char *)data + data->toName;
    }
    return NULL;
}

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B160C);
    }
    return *self;
}

static inline void ResNode_Init(ResNode *self, void *data) {
    *self = (ResNode)data;
    if (((u32)data & 3) != 0) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C18, 0x2C, lbl_80267BF0);
    }
}

static inline void ResNode_GetChild(ResNode *self, ResNode *child) {
    ResNodeData *data = ResNode_ref(self);

    if (data->toChild != 0) {
        ResNode_Init(child, (u8 *)data + data->toChild);
    } else {
        ResNode_Init(child, NULL);
    }
}

static inline u32 ResNode_GetID(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C80, 0x38, lbl_80267C60);
    }
    if (*self != NULL) {
        return (*self)->id;
    }
    return 0;
}

typedef struct OpeningCut {
    /* 0x0000 */ s32 cutNo;
    /* 0x0004 */ s32 lastFrame;
    /* 0x0008 */ const char *cameraName;
    /* 0x000C */ const char *modelNames[100];
    /* 0x019C */ const char *animNames[100];
    /* 0x032C */ s32 modelFileNo[100];
    /* 0x04BC */ const char *skyName;
    /* 0x04C0 */ s32 skyFileNo;
    /* 0x04C4 */ const char *effectNames[100];
    /* 0x0654 */ const char *effectModels[100];
    /* 0x07E4 */ const char *effectNodes[100];
    /* 0x0974 */ Vec3f effectOffset[100];
    /* 0x0E24 */ Vec3f effectRotate[100];
    /* 0x12D4 */ s32 effectStart[100];
    /* 0x1464 */ s32 effectFileNo[100];
    /* 0x15F4 */ s32 effectModelNo[100]; /* the model the effect hangs on */
    /* 0x1784 */ u32 effectMtxId[100];
    /* 0x1914 */ s32 captureFrame;
    /* 0x1918 */ s32 crossFadeStart;
    /* 0x191C */ s32 crossFadeEnd;
} OpeningCut; /* size 0x1920 */

typedef struct Opening {
    /* 0x0000 */ s32 state;
    /* 0x0004 */ void *archive;
    /* 0x0008 */ void *movieText;
    /* 0x000C */ void **modelFiles;
    /* 0x0010 */ void **cutFiles;
    /* 0x0014 */ void *effectFiles;
    /* 0x0018 */ s32 modelFileCount;
    /* 0x001C */ s32 effectFileCount;
    /* 0x0020 */ OpeningCut *cuts;
    /* 0x0024 */ s32 cutIndex;
    /* 0x0028 */ s32 cutCount;
    /* 0x002C */ s32 frame;
    /* 0x0030 */ void *sceneRes;
    /* 0x0034 */ void *res[100];
    /* 0x01C4 */ void *models[100];
    /* 0x0354 */ void *subModels[100]; /* models whose name ends with "Eff" */
    /* 0x04E4 */ void *anmSets[100];
    /* 0x0674 */ void *subAnmSets[100];
    /* 0x0804 */ f32 modelMtx[100][3][4];
    /* 0x1AC4 */ void *skyModel;
    /* 0x1AC8 */ void **effectHandles;
    /* 0x1ACC */ void *effects[100];
} Opening;

extern void *g_effectManager;

void *operator_new(u32 size, s32 heap);
u32 strlen(const char *text);
int strcmp(const char *a, const char *b);
void *File_GetData(void *self);
void *G3dResource_ctor(void *self, void *file);
void *G3dResource_dtor(void *self, s32 flag);
s32 G3dResource_GetResMdlNumEntries(void *self);
ResMdl G3dResource_GetResMdlByIndex(void *self, s32 index);
s32 G3dResource_GetResAnmChrNumEntries(void *self);
void *Model_ctorRes(void *self, void *res, s32 index);
void *Model_ctorFile(void *self, void *file, s32 index);
void *Model_dtor(void *self, s32 flag);
s32 Model_IsValid(void *self);
void Model_ClearOutlineIds(void *self);
void Model_SetOutlineIds(void *self, s32 id);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
s32 Model_GetResNode(void *self, s32 index, ResNode *node);
void *AnmSet_ctorSharedName(void *self, void *res, void *model, const char *name, s32 loop);
void *EffectManager_CreateEffect(void *self, void *file);

/* creates the models, animations and effects of one cut */
static inline const char **OpeningCut_GetEffectModels(OpeningCut *cut) {
    return cut->effectModels;
}

/* Loads one cut of the opening demo: makes the models with their animations, the sky and the effects that the
 * movie text names for this cut. */
void COpening_SetupCut(Opening *self, s32 cut) {
    void *file;
    void *res;
    void *sceneFile;
    s32 i;
    s32 j;

    /* scene file of this cut: camera and animations */
    if (self->sceneRes != NULL) {
        G3dResource_dtor(self->sceneRes, 1);
        self->sceneRes = NULL;
    }
    sceneFile = File_GetData(self->cutFiles[cut]);
    res = operator_new(4, 1);
    if (res != NULL) {
        res = G3dResource_ctor(res, sceneFile);
    }
    self->sceneRes = res;
    {

        for (i = 0; i < 100; i++) {
            void *object;
            void *modelFile;

            /* place not used */
            if (self->cuts[cut].modelNames[i] == NULL) {
                continue;
            }
            modelFile = File_GetData(self->modelFiles[self->cuts[cut].modelFileNo[i]]);
            object = operator_new(4, 1);
            if (object != NULL) {
                object = G3dResource_ctor(object, modelFile);
            }
            self->res[i] = object;
            /* model 0 (probably the background) has no outline */
            if (i == 0) {
                object = operator_new(0x34, 1);
                if (object != NULL) {
                    object = Model_ctorRes(object, self->res[i], 0);
                }
                self->models[i] = object;
                Model_ClearOutlineIds(self->models[i]);
            } else {
                /* the other files can hold two models: the main one and one whose name ends with "Eff" */
                s32 count = G3dResource_GetResMdlNumEntries(self->res[i]);

                for (j = 0; j < count; j++) {
                    ResMdl mdl = G3dResource_GetResMdlByIndex(self->res[i], j);
                    const char *name = ResMdl_GetName(&mdl);
                    u32 suffix = strlen(name) - 3;

                    if (strcmp(name + suffix, lbl_80259000 + 0xC9 /* "Eff" */) == 0) {
                        object = operator_new(0x34, 1);
                        if (object != NULL) {
                            object = Model_ctorRes(object, self->res[i], j);
                        }
                        /* effect part of the model, with its own animation from the same file */
                        self->subModels[i] = object;
                        /* note that a bad effect part deletes the main model, not itself */
                        if (!Model_IsValid(self->subModels[i])) {
                            if (self->models[i] != NULL) {
                                Model_dtor(self->models[i], 1);
                                self->models[i] = NULL;
                            }
                        }
                        Model_ClearOutlineIds(self->subModels[i]);
                        if (self->subModels[i] != NULL) {
                            ResMdl subMdl = G3dResource_GetResMdlByIndex(self->res[i], j);
                            const char *subName = ResMdl_GetName(&subMdl);

                            object = operator_new(0x28, 1);
                            if (object != NULL) {
                                object = AnmSet_ctorSharedName(object, self->res[i], self->subModels[i], subName, 1);
                            }
                            self->subAnmSets[i] = object;
                        }
                    } else {
                        object = operator_new(0x34, 1);
                        if (object != NULL) {
                            object = Model_ctorRes(object, self->res[i], j);
                        }
                        self->models[i] = object;
                        /* main model, drawn with an outline */
                        Model_SetOutlineIds(self->models[i], 4);
                        if (!Model_IsValid(self->models[i])) {
                            if (self->models[i] != NULL) {
                                Model_dtor(self->models[i], 1);
                                self->models[i] = NULL;
                            }
                        }
                    }
                }
            }
        }
    }
    G3dResource_GetResAnmChrNumEntries(self->sceneRes);
    {

        for (i = 0; i < 100; i++) {
            /* animations come from the scene file */
            if (self->cuts[cut].animNames[i] != NULL && self->models[i] != NULL) {
                void *anm = operator_new(0x28, 1);

                if (anm != NULL) {
                    anm = AnmSet_ctorSharedName(anm, self->sceneRes, self->models[i], self->cuts[cut].animNames[i], 1);
                }
                self->anmSets[i] = anm;
            }
        }
    }
    /* sky */
    if (self->cuts[cut].skyName != NULL) {
        void *model;

        file = File_GetData(self->modelFiles[self->cuts[cut].skyFileNo]);
        model = operator_new(0x34, 1);
        if (model != NULL) {
            model = Model_ctorFile(model, file, 0);
        }
        self->skyModel = model;
        Model_ClearOutlineIds(self->skyModel);
    }
    {
        s32 i;

        for (i = 0; i < 100; i++) {
            s32 modelNo;
            u32 mtxId;
            s32 k;
            ResNode child;
            ResNode node;

            /* effects; a negative number means that the place is not used */
            if (self->cuts[cut].effectFileNo[i] < 0) {
                continue;
            }
            self->effects[i] = EffectManager_CreateEffect(g_effectManager, self->effectHandles[self->cuts[cut].effectFileNo[i]]);
            modelNo = 0;
            /* find the model to which the effect belongs */
            for (k = 0; k < 100; k++) {
                if (self->cuts[cut].modelNames[k] != NULL && strcmp(OpeningCut_GetEffectModels(&self->cuts[cut])[i], self->cuts[cut].modelNames[k]) == 0) {
                    modelNo = k;
                    break;
                }
            }
            self->cuts[cut].effectModelNo[i] = modelNo;
            /* find the node of that model which the effect follows; if it is missing, take the first child of the root node */
            mtxId = 0;
            if (self->models[modelNo] != NULL) {
                node = NULL;
                if (Model_FindNode(self->models[modelNo], self->cuts[cut].effectNodes[i], &node)) {
                    mtxId = ResNode_GetID(&node);
                } else if (Model_GetResNode(self->models[modelNo], 0, &node)) {
                    ResNode_GetChild(&node, &child);
                    if (child != NULL) {
                        mtxId = ResNode_GetID(&child);
                    }
                }
            }
            self->cuts[cut].effectMtxId[i] = mtxId;
        }
    }
}
