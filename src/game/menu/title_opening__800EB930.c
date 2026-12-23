/* game/menu/title_opening__800EB930.c: COpening_DrawPre. Belongs to game/menu/title_opening.c, kept apart because its declarations differ from its neighbours'. */
/* 800EB930 size 0x484 tested: updates effects, draws model shadows/first pass | live: off during the opening: the sparks and flames at the wheels are gone, models stay; on: back */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma use_lmw_stmw off
#include "wb/nw4r_vec3.h"

typedef struct Mtx34 {
    f32 m[3][4];
} Mtx34;

/* nw4r::g3d::ResNodeData */
typedef struct ResNodeData {
    /* 0x00 */ u8 unk0[0x10];
    /* 0x10 */ u32 mtxId;
    /* 0x14 */ u8 unk14[0x24];
    /* 0x38 */ VEC3 translate;
} ResNodeData;

/* nw4r::g3d::ScnMdlSimple */
typedef struct ScnMdl {
    /* 0x000 */ u8 unk0[0xEC];
    /* 0x0EC */ Mtx34 *worldMtx;
    /* 0x0F0 */ u8 unkF0[0x12];
    /* 0x102 */ u16 worldMtxCount;
} ScnMdl;

typedef struct Model {
    /* 0x0 */ void *res;
    /* 0x4 */ ScnMdl *scnMdl;
} Model;

typedef struct OpeningCut {
    /* 0x0000 */ s32 cutNo;
    /* 0x0004 */ s32 lastFrame;
    /* 0x0008 */ const char *cameraName;
    /* 0x000C */ u8 unkC[0x968];
    /* 0x0974 */ VEC3 effectOffset[100];
    /* 0x0E24 */ VEC3 effectRotate[100]; /* degrees */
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
    /* 0x0004 */ u8 unk4[0x1C];
    /* 0x0020 */ OpeningCut *cuts;
    /* 0x0024 */ s32 cutIndex;
    /* 0x0028 */ s32 cutCount;
    /* 0x002C */ s32 frame;
    /* 0x0030 */ void *sceneRes;
    /* 0x0034 */ void *res[100];
    /* 0x01C4 */ Model *models[100];
    /* 0x0354 */ Model *subModels[100];
    /* 0x04E4 */ void *anmSets[100];
    /* 0x0674 */ void *subAnmSets[100];
    /* 0x0804 */ Mtx34 modelMtx[100];
    /* 0x1AC4 */ void *skyModel;
    /* 0x1AC8 */ void **effectHandles;
    /* 0x1ACC */ void *effects[100];
} Opening;

extern "C" {
extern void *g_sceneManager;
extern const char lbl_80259000[]; /* pooled strings, "DW_CNT" at 0x2E, "waist" at 0x35 */
extern const char lbl_8026FCE0[]; /* "g3d_resnode_ac.h" */
extern const char lbl_8026FCC0[]; /* "NW4R:Failed assertion IsValid()" */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1608[4]; /* "ref" */

void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void *SceneManager_GetLayer(void *self, s32 layer);
void *Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flag);
void Mtx34_Translate(Mtx34 *self, const VEC3 *trans);
void Mtx34_RotateX(Mtx34 *self, f32 angle);
void Mtx34_RotateY(Mtx34 *self, f32 angle);
void Mtx34_RotateZ(Mtx34 *self, f32 angle);
void GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(const ScnMdl *self, Mtx34 *out, s32 type, u32 mtxId);
void Effect_SetMtx(void *self, const Mtx34 *mtx);
void Effect_Update(void *self);
s32 Model_FindNode(Model *self, const char *name, void *node);
void Model_DrawMtx(void *model, void *layer, Mtx34 *mtx, void *color);
}

/* nw4r::g3d::ResNode */
struct ResNode {
    ResNodeData *data;

    ResNode(ResNodeData *p) : data(p) {}

    bool IsValid() const {
        return data != NULL;
    }

    u32 GetMtxID() const {
        if (!IsValid()) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_8026FCE0, 0x53, lbl_8026FCC0);
        }
        return IsValid() ? data->mtxId : 0;
    }

    ResNodeData &ref() {
        if (!IsValid()) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1608);
        }
        return *data;
    }
};

static inline f32 DegToRad(f32 degrees) {
    return 3.1415927f * degrees / 180.0f;
}

static inline ScnMdl *GetScnMdl(Opening *self, s32 modelNo) {
    return self->models[modelNo]->scnMdl;
}

/* draw the sub model so that the node of the model is its origin */
static inline void DrawSubModel(Opening *self, s32 modelNo, ResNode &node, void *layer) {
    u32 mtxId = node.GetMtxID();
    ScnMdl *scnMdl = GetScnMdl(self, modelNo);

    if (mtxId < scnMdl->worldMtxCount) {
        VEC3 offset = node.ref().translate * -1.0f;

        self->modelMtx[modelNo] = scnMdl->worldMtx[mtxId];
        Mtx34_Translate(&self->modelMtx[modelNo], &offset);
        Model_DrawMtx(self->subModels[modelNo], layer, &self->modelMtx[modelNo], NULL);
    }
}

extern "C" {
/* move the effects with their models and draw the sub models on the two attachment nodes */
void COpening_DrawPre(Opening *self) {
    if (self->state == 4) {
        void *layer = SceneManager_GetLayer(g_sceneManager, 20);
        for (s32 i = 0; i < 100; i++) {
            if (self->cuts[self->cutIndex].effectFileNo[i] >= 0 && self->cuts[self->cutIndex].effectStart[i] <= self->frame) {
                ScnMdl *scnMdl = self->models[self->cuts[self->cutIndex].effectModelNo[i]]->scnMdl;
                u32 mtxId = self->cuts[self->cutIndex].effectMtxId[i];
                Mtx34 mtx;

                Mtx34_ctor(&mtx);
                GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(scnMdl, &mtx, 1, mtxId);
                Mtx34_Translate(&mtx, &self->cuts[self->cutIndex].effectOffset[i]);
                Mtx34_RotateX(&mtx, DegToRad(self->cuts[self->cutIndex].effectRotate[i].x));
                Mtx34_RotateY(&mtx, DegToRad(self->cuts[self->cutIndex].effectRotate[i].y));
                Mtx34_RotateZ(&mtx, DegToRad(self->cuts[self->cutIndex].effectRotate[i].z));
                Effect_SetMtx(self->effects[i], &mtx);
                Effect_Update(self->effects[i]);
                Mtx34_dtor(&mtx, -1);
            }
        }
        for (s32 i = 0; i < 100; i++) {
            if (self->models[i] != NULL && self->subModels[i] != NULL) {
                ResNode node(NULL);

                if (Model_FindNode(self->models[i], lbl_80259000 + 0x2E, &node)) {
                    DrawSubModel(self, i, node, layer);
                } else if (Model_FindNode(self->models[i], lbl_80259000 + 0x35, &node)) {
                    DrawSubModel(self, i, node, layer);
                }
            }
        }
    }
}
}
#pragma cplusplus reset
