/* game/engine/race_racer__8002626C.c: Racer_LoadModels. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002626C size 0x1128 proven: loads rider and bike models, node names */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3a.h"
extern "C" {
struct ContactRecord { u8 unk0[0x44]; s32 active; /* 0x44 */ };
struct BikeParam { u8 unk0[0xC]; VEC3 center; /* 0x0C */ f32 mass; /* 0x18 */ };
struct RigidBody { u8 unk0[0xA8]; f32 maxSpeed; /* 0xA8 */ };
struct BikeCollider { u8 unk0[0x4F8]; f32 margin; /* 0x4F8 */ };
struct ModelColor { u8 r, g, b; };
struct RaceCtrl { virtual void Reset(); };
struct RacerView;
struct RaceMonster {
    u8 unk0[0x28];
    void *duel; /* 0x28 */
    RacerView *racer; /* 0x2C */
};
/* what the race parameters say about one racer */
struct RacerEntry {
    s32 riderId; /* 0x00 */
    s32 unk4; /* 0x04, 0: the motions of the rider have their own names */
    u8 unk8[0xC];
    s32 pad; /* 0x14 */
    s32 unk18;
    s32 kind; /* 0x1C, 1 driven by the game */
};
struct RacerView {
    RaceCtrl *controller; /* 0x000 */
    RaceCtrl *playerCtrl; /* 0x004 */
    RaceCtrl *aiCtrl; /* 0x008 */
    void *tutorialCtrl; /* 0x00C */
    void *duel; /* 0x010 */
    RaceMonster *monster; /* 0x014 */
    s32 unk18; /* 0x018 */
    void *telop; /* 0x01C */
    void *stage; /* 0x020 */
    void *raceManager; /* 0x024 */
    void *resource; /* 0x028 */
    s32 index; /* 0x02C */
    u8 isHuman; /* 0x030 */
    s32 unk34; /* 0x034 */
    void *bikeModel; /* 0x038, ModelGroup */
    void *bikeModel2; /* 0x03C, ModelGroup */
    void *models40[2]; /* 0x040, Model */
    void *models48[2]; /* 0x048, Model */
    void *resources50[2]; /* 0x050, G3dResource */
    void *anmSets58[2]; /* 0x058, AnmSet */
    void *anmSets60[2]; /* 0x060, AnmSet */
    void *anms68[2]; /* 0x068, Anm */
    void *anm70; /* 0x070, Anm */
    void *riderModel; /* 0x074, ModelGroup */
    void *resources78[2]; /* 0x078, G3dResource */
    void *models80[2]; /* 0x080, Model */
    void *motions[2][6]; /* 0x088, Motion */
    void *motionBlends[2]; /* 0x0B8, AnmBlend */
    void *anmsC0[2]; /* 0x0C0, Anm */
    u8 hasMotions[2]; /* 0x0C8, all motions were found */
    s32 motionIdC[2]; /* 0x0CC, places of the last two motions in the blend, -1 none */
    s32 motionIdD[2]; /* 0x0D4 */
    void *anmObjs[2]; /* 0x0DC */
    s32 headNodeId; /* 0x0E4 */
    s32 wheelNodeIds[2][3]; /* 0x0E8 */
    s32 armNodeIds[2][3]; /* 0x100 */
    f32 armLengths[2][3]; /* 0x118 */
    f32 unk130[2][3]; /* 0x130 */
    VEC3 forkPositions[2]; /* 0x148 */
    VEC3 forkDirections[2]; /* 0x160 */
    void *partModels[5]; /* 0x178, Model */
    CMtx34 partMtx[5]; /* 0x18C */
    s16 tireEffectType[3]; /* 0x27C */
    void *tireEffects[3]; /* 0x284, Effect */
    s32 tireEffectTime[3]; /* 0x290 */
    void *boostEffects[7]; /* 0x29C, Effect */
    VEC3 monsterPos; /* 0x2B8 */
    VEC3 followOffset; /* 0x2C4 */
    f32 followDistance; /* 0x2D0 */
    u8 unk2D4[0x14];
    f32 unk2E8; /* 0x2E8 */
    f32 maxSteer; /* 0x2EC */
    VEC3 startPos; /* 0x2F0 */
    f32 startAngle; /* 0x2FC */
    s32 riderId; /* 0x300 */
    s32 unk304; /* 0x304 */
    f32 angleY; /* 0x308, radians */
    CMtx34 worldMtx; /* 0x30C */
    CMtx34 mtx33C; /* 0x33C */
    CMtx34 bodyMtx; /* 0x36C */
    CMtx34 headingMtx; /* 0x39C */
    CMtx34 mtx3CC; /* 0x3CC */
    CMtx34 mtx3FC; /* 0x3FC */
    VEC3 pos; /* 0x42C */
    VEC3 velocity; /* 0x438 */
    VEC3 unk444; /* 0x444 */
    VEC3 groundNormal; /* 0x450 */
    VEC3 unk45C; /* 0x45C */
    u8 steerLocked; /* 0x468 */
    s32 unk46C; /* 0x46C */
    void *surface; /* 0x470 */
    u8 blendColor; /* 0x474 */
    f32 timeStep; /* 0x478 */
    f32 accel; /* 0x47C */
    f32 brake; /* 0x480 */
    f32 steer; /* 0x484 */
    u8 reverse; /* 0x488 */
    f32 steerSmooth; /* 0x48C */
    f32 steerAngle; /* 0x490 */
    f32 unk494[2]; /* 0x494 */
    f32 brakeForce[2]; /* 0x49C, front, rear */
    f32 wheelLoad[2]; /* 0x4A4 */
    f32 weightRate[2]; /* 0x4AC */
    u8 unk4B4[0x10];
    f32 weight; /* 0x4C4 */
    void *modelParam; /* 0x4C8 */
    BikeParam *bikeParam; /* 0x4CC */
    RigidBody *rigidBody; /* 0x4D0 */
    void *engine; /* 0x4D4 */
    void *wheels[2]; /* 0x4D8, BikeWheel: front, rear */
    f32 tilt; /* 0x4E0 */
    BikeCollider *collider; /* 0x4E4 */
    BikeCollider *collider2; /* 0x4E8 */
    ContactRecord *contacts; /* 0x4EC, 3 records */
    ContactRecord *contacts2; /* 0x4F0, 5 records */
    s32 levels[3]; /* 0x4F4, speed, acceleration, handling */
    u8 wheelContact[2]; /* 0x500 */
    s32 rank; /* 0x504 */
    u32 flags; /* 0x508 */
    s16 downTimer; /* 0x50C */
    s16 turnTimer; /* 0x50E */
    u8 unk510; /* 0x510 */
    s16 lap; /* 0x512 */
    s16 maxLap; /* 0x514 */
    s16 invincibleTimer; /* 0x516 */
    s16 downCount; /* 0x518 */
    s8 boostCount[3]; /* 0x51A */
    s8 boostTotal; /* 0x51D */
    s32 timer520; /* 0x520 */
    s32 rankAtLap; /* 0x524 */
    s32 engineSound; /* 0x528 */
    f32 engineVolume; /* 0x52C */
    f32 enginePitch; /* 0x530 */
    f32 enginePitchExp; /* 0x534 */
    f32 enginePitchStep; /* 0x538 */
    f32 engineFade; /* 0x53C */
    s32 engineSoundState; /* 0x540 */
    s32 sounds[7]; /* 0x544 */
    u8 inTunnel; /* 0x560 */
    s32 unk564; /* 0x564 */
    u8 soundEnabled; /* 0x568 */
    s32 unk56C; /* 0x56C */
    s32 blinkCounter; /* 0x570 */
    s32 blinkInterval; /* 0x574 */
    u8 blinkOn; /* 0x578 */
    u8 unk579;
    u8 modelEffectOn; /* 0x57A */
    void *modelEffect; /* 0x57C, RacerEffect */
    u8 spinning; /* 0x580 */
    s32 spinTimer; /* 0x584 */
    s32 noAccelTimer; /* 0x588 */
    f32 speedLimit; /* 0x58C */
    s32 speedLimitTimer; /* 0x590 */
    s32 unk594; /* 0x594 */
    f32 unk598; /* 0x598 */
    s32 unk59C; /* 0x59C */
    u32 eventBits; /* 0x5A0 */
    s32 timer5A4; /* 0x5A4 */
    s16 finishState; /* 0x5A8 */
    s32 unk5AC; /* 0x5AC */
    s32 unk5B0; /* 0x5B0 */
    f32 unk5B4; /* 0x5B4 */
    u8 unk5B8[0x4];
    s32 retireState; /* 0x5BC */
    s32 retireTimer; /* 0x5C0 */
    s32 unk5C4; /* 0x5C4 */
    u8 unk5C8; /* 0x5C8 */
};

/* names of nodes and animations in the model files */
static const char wheelNodeNames[2][0x10] = {"TIRE_F", "TIRE_R"};
static const char armNodeNames[2][0x10] = {"SUS_F", "SUS_R"};
static const char motionNames[6][0x20] = {"Move", "Stop", "Left", "Right", "Remote", "Start"};
static const char colorAnmName[0x20] = "Solid";
static const char riderMotionNames[16][6][0x20] = {
    {"c01_c01_Move", "c01_c01_Stop", "c01_c01_Left", "c01_c01_Right", "Remote", "Start"},
    {"c01_c00_Move", "c01_c00_Stop", "c01_c00_Left", "c01_c00_Right", "Remote", "Start"},
    {"c01_c02_Move", "c01_c02_Stop", "c01_c02_Left", "c01_c02_Right", "Remote", "Start"},
    {"c01_c06_Move", "c01_c06_Stop", "c01_c06_Left", "c01_c06_Right", "Remote", "Start"},
    {"c01_c03_Move", "c01_c03_Stop", "c01_c03_Left", "c01_c03_Right", "Remote", "Start"},
    {"c01_c04_Move", "c01_c04_Stop", "c01_c04_Left", "c01_c04_Right", "Remote", "Start"},
    {"c01_c05_Move", "c01_c05_Stop", "c01_c05_Left", "c01_c05_Right", "Remote", "Start"},
    {"c01_c08_Move", "c01_c08_Stop", "c01_c08_Left", "c01_c08_Right", "Remote", "Start"},
    {"c01_c09_Move", "c01_c09_Stop", "c01_c09_Left", "c01_c09_Right", "Remote", "Start"},
    {"c01_c10_Move", "c01_c10_Stop", "c01_c10_Left", "c01_c10_Right", "Remote", "Start"},
    {"c01_c11_Move", "c01_c11_Stop", "c01_c11_Left", "c01_c11_Right", "Remote", "Start"},
    {"c01_c12_Move", "c01_c12_Stop", "c01_c12_Left", "c01_c12_Right", "Remote", "Start"},
    {"c01_c07_Move", "c01_c07_Stop", "c01_c07_Left", "c01_c07_Right", "Remote", "Start"},
    {"c01_c13_Move", "c01_c13_Stop", "c01_c13_Left", "c01_c13_Right", "Remote", "Start"},
    {"c01_c14_Move", "c01_c14_Stop", "c01_c14_Left", "c01_c14_Right", "Remote", "Start"},
    {"c01_c15_Move", "c01_c15_Stop", "c01_c15_Left", "c01_c15_Right", "Remote", "Start"},
};

/* the string literals of this file in one block: "Eff", "Head", "MNS_POS", "EFF_CNT" */
extern const char lbl_8024453C[0x19];
#define STR_EFF (lbl_8024453C + 0)
#define STR_HEAD (lbl_8024453C + 4)
#define STR_MNS_POS (lbl_8024453C + 9)
#define STR_EFF_CNT (lbl_8024453C + 0x11)

/* nw4r handles */
struct ResMdlData { u8 unk0[0x48]; s32 nameOffset; /* 0x48 */ };
struct ResAnmData { u8 unk0[0x18]; s32 nameOffset; /* 0x18 */ };
struct ResNodeData {
    u8 unk0[0xC];
    s32 id; /* 0x0C */
    u8 unk10[0x10];
    VEC3 scale; /* 0x20 */
    VEC3 rotate; /* 0x2C */
    VEC3 translate; /* 0x38 */
};
struct ResNode { ResNodeData *data; };

/* texts of the inlined nw4r accessors: file, format, class, function */
extern const char lbl_80267BE0[], lbl_80267BC0[]; /* "g3d_resmdl_ac.h", "%s::%s: Object not valid." */
extern const char lbl_803B11A4[8], lbl_803B119C[8]; /* "ResMdl", "ref" */
extern const char lbl_80267CBC[], lbl_80267CA0[], lbl_80267C94[]; /* "g3d_resanmclr_ac.h", format, "ResAnmClr" */
extern const char lbl_803B1194[8];
extern const char lbl_80267AE0[], lbl_80267AC4[], lbl_80267AB8[]; /* "g3d_resanmchr_ac.h", format, "ResAnmChr" */
extern const char lbl_803B1190[8];
extern const char lbl_80267C80[], lbl_80267C60[]; /* "g3d_resnode_ac.h", "NW4R:Failed assertion IsValid()" */
extern const char lbl_80267C48[], lbl_80267C2C[]; /* "g3d_resnode_ac.h", format */
extern const char lbl_803B11B0[8], lbl_803B1198[8]; /* "ResNode", "ref" */

void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);
u32 strlen(const char *str);
s32 strcmp(const char *a, const char *b);
void *operator_new(u32 size, s32 heap);
void *RaceResource_GetBikeModel(void *self, s32 entry, s32 detail);
void *RaceResource_GetBikeTexture(void *self, s32 entry, s32 detail);
void *RaceResource_GetRiderModel(void *self, s32 entry, s32 detail);
void *RaceResource_GetRiderTexture(void *self, s32 entry, s32 detail);
void *RaceResource_GetBikeShadow(void *self);
void *G3dResource_ctor(void *self, void *file);
s32 G3dResource_GetResMdlNumEntries(void *self);
s32 G3dResource_GetResAnmChrNumEntries(void *self);
s32 G3dResource_GetResAnmClrNumEntries(void *self);
ResMdlData *G3dResource_GetResMdlByIndex(void *self, s32 index);
ResAnmData *G3dResource_GetResAnmChrByIndex(void *self, s32 index);
ResAnmData *G3dResource_GetResAnmClrByIndex(void *self, s32 index);
void *Model_ctorRes(void *self, void *resource, s32 index);
void *Model_ctorFile(void *self, void *file, s32 index);
u8 Model_SetOutlineIds(void *self, s32 firstId);
void Model_ClearOutlineIds(void *self);
void Model_BindAllTextures(void *self, void *file);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
void *AnmSet_ctorName(void *self, void *file, void *model, const char *name, s32 attach);
void *Anm_ctorIndex(void *self, void *resource, void *model, s32 kind, s32 index, s32 attach);
void Anm_SetRate(void *self, f32 rate);
void Anm_SetFrame(void *self, f32 frame);
void *Motion_ctorRes(void *self, void *resource, void *model, s32 index, s32 attach);
void *Motion_GetAnmObj(void *self);
void *AnmBlend_ctor(void *self, void *model, s32 kind, s32 max);
s32 AnmBlend_Add(void *self, void *anmObj);
void AnmBlend_SetWeight(void *self, s32 index, f32 weight);
void *AnmBlend_GetObj(void *self);
void *ModelGroup_ctor(void *self, s32 maxCount);
void ModelGroup_Add(void *self, void *model);
void ModelGroup_SetLODFunc(void *self, void *func);
s32 ScnObj_IsFarFromCamera(void *object);
RaceCtrl *CRacePlayerCtrl_ctor(void *self);
void CRacePlayerCtrl_Init(RaceCtrl *self, s32 index, s32 pad, s32 a, s32 b);
RaceCtrl *CRaceAICtrl_ctor(void *self);
void CRaceAICtrl_Init(RaceCtrl *self);
RaceMonster *RaceMonster_ctor(void *self);
void RaceMonster_Init(RaceMonster *self, void *resource);
void RacerEffect_SetFiles(void *self, void *resource);
void RacerEffect_Stop(void *self);
void Model_SetAnim(void *model, void *anmObj);
void Mtx34_Identity(CMtx34 *self);
void Mtx34_ctor(MTX34 *self);
void Mtx34_dtor(MTX34 *self, s16 inCharge);
void Mtx34_SetRotXYZRadV(MTX34 *self, const VEC3 *angles);
VEC3 Mtx34_MultVec(const MTX34 *self, const VEC3 &vec);
f32 Vec3_Length(const VEC3 *self);

static inline const char *ResMdl_GetName(ResMdlData *mdl) {
    if (mdl == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267BE0, 0x72, lbl_80267BC0, lbl_803B11A4, lbl_803B119C);
    }
    return mdl->nameOffset != 0 ? (const char *)mdl + mdl->nameOffset : NULL;
}
static inline const char *ResAnmClr_GetName(ResAnmData *anm) {
    if (anm == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267CBC, 0x27, lbl_80267CA0, lbl_80267C94, lbl_803B1194);
    }
    return anm->nameOffset != 0 ? (const char *)anm + anm->nameOffset : NULL;
}
static inline const char *ResAnmChr_GetName(ResAnmData *anm) {
    if (anm == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267AE0, 0x27, lbl_80267AC4, lbl_80267AB8, lbl_803B1190);
    }
    return anm->nameOffset != 0 ? (const char *)anm + anm->nameOffset : NULL;
}
static inline s32 ResNode_GetID(ResNode *self) {
    if (self->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C80, 0x38, lbl_80267C60);
    }
    return self->data != NULL ? self->data->id : 0;
}
static inline ResNodeData &ResNode_Ref(ResNode *self) {
    if (self->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1198);
    }
    return *self->data;
}
static inline const VEC3 &ResNode_GetTranslate(ResNode *self) { return ResNode_Ref(self).translate; }
static inline f32 DegToRad(f32 degrees) { return 3.1415927f * degrees / 180.0f; }
/* the models are made in units of 0.1 m */
static inline VEC3 ResNode_GetTranslateMeters(ResNode *self) {
    VEC3 out;
    VEC3Scale(&out, &ResNode_GetTranslate(self), 0.1f);
    return out;
}
static inline f32 VEC3_Length(VEC3 v) { return Vec3_Length(&v); }

/* new (1) Type(...): the constructor runs only when there was memory */
#define NEW0(size, ctor) ((made = operator_new(size, 1)) != NULL ? (made = ctor(made)) : made)
#define NEW(size, ctor, a) ((made = operator_new(size, 1)) != NULL ? (made = ctor(made, a)) : made)
#define NEW2(size, ctor, a, b) ((made = operator_new(size, 1)) != NULL ? (made = ctor(made, a, b)) : made)
#define NEW3(size, ctor, a, b, c) ((made = operator_new(size, 1)) != NULL ? (made = ctor(made, a, b, c)) : made)
#define NEW4(size, ctor, a, b, c, d) ((made = operator_new(size, 1)) != NULL ? (made = ctor(made, a, b, c, d)) : made)
#define NEW5(size, ctor, a, b, c, d, e) ((made = operator_new(size, 1)) != NULL ? (made = ctor(made, a, b, c, d, e)) : made)
/* makes the models, motions and controllers of one racer from the loaded files */
void Racer_LoadModels(RacerView *self, s32 index, RacerEntry *entry, void *resource, s32 a5) {
    void *made;

    self->resource = resource;
    self->index = index;
    self->isHuman = 1;
    if (entry->kind == 1) {
        self->isHuman = 0;
    }
    self->riderId = entry->riderId;
    self->unk304 = entry->unk4;

    u8 outlineId = 0;
    self->bikeModel = NEW(0x38, ModelGroup_ctor, 2);
    self->bikeModel2 = NEW(0x38, ModelGroup_ctor, 2);
    for (s32 i = 0; i < 2; i++) {
        void *file = RaceResource_GetBikeModel(resource, index, i);
        s32 bodyIndex = 0;
        s32 effectIndex = -1;

        self->resources50[i] = NEW(4, G3dResource_ctor, file);
        s32 modelCount = G3dResource_GetResMdlNumEntries(self->resources50[i]);
        for (s32 j = 0; j < modelCount; j++) {
            const char *name = ResMdl_GetName(G3dResource_GetResMdlByIndex(self->resources50[i], j));
            s32 start = strlen(name) - 3;
            if (strcmp(name + start, STR_EFF) == 0) {
                effectIndex = j;
                if (j == 0) {
                    bodyIndex = 1;
                }
            }
        }
        self->models40[i] = NEW2(0x34, Model_ctorRes, self->resources50[i], bodyIndex);
        outlineId = Model_SetOutlineIds(self->models40[i], outlineId);
        if (effectIndex >= 0) {
            self->models48[i] = NEW2(0x34, Model_ctorRes, self->resources50[i], effectIndex);
            Model_ClearOutlineIds(self->models48[i]);
        }
        for (s32 j = 0; j < 2; j++) {
            void *texture = RaceResource_GetBikeTexture(resource, index, j);
            if (texture != NULL) {
                Model_BindAllTextures(self->models40[i], texture);
                if (self->models48[i] != NULL) {
                    Model_BindAllTextures(self->models48[i], texture);
                }
            }
        }
        if (effectIndex >= 0) {
            const char *name = ResMdl_GetName(G3dResource_GetResMdlByIndex(self->resources50[i], effectIndex));
            self->anmSets60[i] = NEW4(0x28, AnmSet_ctorName, file, self->models48[i], name, 1);
        }
        if (bodyIndex >= 0) {
            const char *name = ResMdl_GetName(G3dResource_GetResMdlByIndex(self->resources50[i], bodyIndex));
            self->anmSets58[i] = NEW4(0x28, AnmSet_ctorName, file, self->models40[i], name, 1);
            s32 anmCount = G3dResource_GetResAnmClrNumEntries(self->resources50[i]);
            for (s32 j = 0; j < anmCount; j++) {
                const char *anmName = ResAnmClr_GetName(G3dResource_GetResAnmClrByIndex(self->resources50[i], j));
                s32 length = strlen(anmName);
                s32 suffixLength = strlen(colorAnmName);
                if (length >= suffixLength && strcmp(anmName + (length - suffixLength), colorAnmName) == 0) {
                    self->anms68[i] = NEW5(0x28, Anm_ctorIndex, self->resources50[i], self->models40[i], 2, j, 0);
                }
            }
        }
        ModelGroup_Add(self->bikeModel, self->models40[i]);
        if (self->models48[i] != NULL) {
            ModelGroup_Add(self->bikeModel2, self->models48[i]);
        }
    }
    ModelGroup_SetLODFunc(self->bikeModel, (void *)ScnObj_IsFarFromCamera);
    ModelGroup_SetLODFunc(self->bikeModel2, (void *)ScnObj_IsFarFromCamera);

    self->riderModel = NEW(0x38, ModelGroup_ctor, 2);
    for (s32 i = 0; i < 2; i++) {
        void *file = RaceResource_GetRiderModel(resource, index, i);

        self->resources78[i] = NEW(4, G3dResource_ctor, file);
        self->models80[i] = NEW2(0x34, Model_ctorRes, self->resources78[i], 0);
        outlineId = Model_SetOutlineIds(self->models80[i], outlineId);
        for (s32 j = 0; j < 2; j++) {
            void *texture = RaceResource_GetRiderTexture(resource, index, j);
            if (texture != NULL) {
                Model_BindAllTextures(self->models80[i], texture);
            }
        }
        s32 motionCount = 0;
        s32 anmCount = G3dResource_GetResAnmChrNumEntries(self->resources78[i]);
        for (s32 j = 0; j < anmCount; j++) {
            const char *name = ResAnmChr_GetName(G3dResource_GetResAnmChrByIndex(self->resources78[i], j));
            s32 length = strlen(name);
            if (entry->unk4 == 0) {
                const char (*names)[0x20] = riderMotionNames[entry->riderId];
                for (s32 k = 0; k < 6; k++) {
                    const char *suffix = names[k];
                    s32 suffixLength = strlen(suffix);
                    if (length >= suffixLength && strcmp(name + (length - suffixLength), suffix) == 0) {
                        self->motions[i][k] = NEW4(0x14, Motion_ctorRes, self->resources78[i], self->models80[i], j, 0);
                        motionCount++;
                        break;
                    }
                }
            } else {
                for (s32 k = 0; k < 6; k++) {
                    const char *suffix = motionNames[k];
                    s32 suffixLength = strlen(suffix);
                    if (length >= suffixLength && strcmp(name + (length - suffixLength), suffix) == 0) {
                        self->motions[i][k] = NEW4(0x14, Motion_ctorRes, self->resources78[i], self->models80[i], j, 0);
                        motionCount++;
                        break;
                    }
                }
            }
        }
        /* a rider without own motions uses the common names */
        if (motionCount == 0 && entry->unk4 == 0) {
            for (s32 j = 0; j < anmCount; j++) {
                const char *name = ResAnmChr_GetName(G3dResource_GetResAnmChrByIndex(self->resources78[i], j));
                s32 length = strlen(name);
                for (s32 k = 0; k < 6; k++) {
                    const char *suffix = motionNames[k];
                    s32 suffixLength = strlen(suffix);
                    if (length >= suffixLength && strcmp(name + (length - suffixLength), suffix) == 0) {
                        self->motions[i][k] = NEW4(0x14, Motion_ctorRes, self->resources78[i], self->models80[i], j, 0);
                        motionCount++;
                        break;
                    }
                }
            }
        }
        self->motionIdC[i] = -1;
        self->motionIdD[i] = -1;
        if (motionCount >= 4) {
            self->motionBlends[i] = NEW3(0x24, AnmBlend_ctor, self->models80[i], 0, 6);
            s32 blendCount = 0;
            for (s32 j = 0; j < 6; j++) {
                if (self->motions[i][j] != NULL) {
                    AnmBlend_Add(self->motionBlends[i], Motion_GetAnmObj(self->motions[i][j]));
                    AnmBlend_SetWeight(self->motionBlends[i], blendCount, 0.0f);
                    if (j == 4) {
                        self->motionIdC[i] = blendCount;
                    } else if (j == 5) {
                        self->motionIdD[i] = blendCount;
                    }
                    blendCount++;
                }
            }
            Model_SetAnim(self->models80[i], AnmBlend_GetObj(self->motionBlends[i]));
            self->hasMotions[i] = 1;
        } else {
            self->hasMotions[i] = 0;
            self->motions[i][0] = NEW4(0x14, Motion_ctorRes, self->resources78[i], self->models80[i], 0, 1);
        }
        s32 colorCount = G3dResource_GetResAnmClrNumEntries(self->resources78[i]);
        for (s32 j = 0; j < colorCount; j++) {
            const char *name = ResAnmClr_GetName(G3dResource_GetResAnmClrByIndex(self->resources78[i], j));
            s32 length = strlen(name);
            s32 suffixLength = strlen(colorAnmName);
            if (length >= suffixLength && strcmp(name + (length - suffixLength), colorAnmName) == 0) {
                self->anmsC0[i] = NEW5(0x28, Anm_ctorIndex, self->resources78[i], self->models80[i], 2, j, 0);
            }
        }
        if (i == 0) {
            self->anm70 = NEW5(0x28, Anm_ctorIndex, self->resources78[i], self->models80[i], 1, 0, 1);
            Anm_SetRate(self->anm70, 0.0f);
            Anm_SetFrame(self->anm70, 0.0f);
        }
        ModelGroup_Add(self->riderModel, self->models80[i]);
    }
    ModelGroup_SetLODFunc(self->riderModel, (void *)ScnObj_IsFarFromCamera);

    ResNode head = {NULL};
    if (Model_FindNode(self->models80[0], STR_HEAD, &head)) {
        self->headNodeId = ResNode_GetID(&head);
    } else {
        self->headNodeId = 0;
    }

    void *shadow = RaceResource_GetBikeShadow(resource);
    for (s32 i = 0; i < 5; i++) {
        self->partModels[i] = NEW2(0x34, Model_ctorFile, shadow, 0);
        Model_ClearOutlineIds(self->partModels[i]);
    }

    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 3; j++) {
            self->wheelNodeIds[i][j] = 0;
            self->armNodeIds[i][j] = 0;
            self->armLengths[i][j] = 0.0f;
        }
    }
    for (s32 i = 0; i < 2; i++) {
        for (s32 j = 0; j < 2; j++) {
            ResNode node = {NULL};
            if (Model_FindNode(self->models40[i], wheelNodeNames[j], &node)) {
                self->wheelNodeIds[i][j] = ResNode_GetID(&node);
                VEC3 position = ResNode_GetTranslate(&node);
                self->armLengths[i][j] = 0.1f * VEC3_Length(position);
            } else {
                self->wheelNodeIds[i][j] = 0;
            }
            if (Model_FindNode(self->models40[i], armNodeNames[j], &node)) {
                self->armNodeIds[i][j] = ResNode_GetID(&node);
                if (j == 0) {
                    self->forkPositions[i] = ResNode_GetTranslate(&node);
                    VEC3 rotate = ResNode_Ref(&node).rotate;
                    rotate.x = DegToRad(rotate.x);
                    rotate.y = DegToRad(rotate.y);
                    rotate.z = DegToRad(rotate.z);
                    MTX34 mtx;
                    Mtx34_ctor(&mtx);
                    Mtx34_SetRotXYZRadV(&mtx, &rotate);
                    self->forkDirections[i] = Mtx34_MultVec(&mtx, VEC3(0.0f, 0.0f, 1.0f));
                    Mtx34_dtor(&mtx, -1);
                }
            } else {
                self->armNodeIds[i][j] = 0;
            }
        }
    }

    ResNode node = {NULL};
    if (Model_FindNode(self->models40[0], STR_MNS_POS, &node)) {
        self->monsterPos = ResNode_GetTranslateMeters(&node);
    } else {
        self->monsterPos = VEC3(0.0f, 1.8f, 0.0f);
    }
    if (Model_FindNode(self->models40[0], STR_EFF_CNT, &node)) {
        self->followOffset = ResNode_GetTranslateMeters(&node);
        VEC3 scale = ResNode_Ref(&node).scale;
        self->followDistance = 0.1f * scale.x;
    } else {
        self->followOffset = VEC3(0.0f, 2.4f, 0.0f);
        self->followDistance = 2.0f;
    }

    if (self->isHuman) {
        self->playerCtrl = (RaceCtrl *)NEW0(0x28, CRacePlayerCtrl_ctor);
        CRacePlayerCtrl_Init(self->playerCtrl, index, entry->pad, 0, a5);
        self->aiCtrl = (RaceCtrl *)NEW0(0x1B0, CRaceAICtrl_ctor);
        CRaceAICtrl_Init(self->aiCtrl);
        self->aiCtrl->Reset();
        self->controller = self->playerCtrl;
    } else {
        self->playerCtrl = (RaceCtrl *)NEW0(0x1B0, CRaceAICtrl_ctor);
        CRaceAICtrl_Init(self->playerCtrl);
        self->controller = self->playerCtrl;
    }
    self->pos = VEC3(0.0f, 0.0f, 0.0f);
    self->angleY = 0.0f;
    Mtx34_Identity(&self->worldMtx);
    self->monster = (RaceMonster *)NEW0(0x1E8, RaceMonster_ctor);
    RaceMonster_Init(self->monster, resource);
    self->monster->racer = self;
    if (self->duel != NULL) {
        self->monster->duel = self->duel;
    }
    RacerEffect_SetFiles(self->modelEffect, resource);
    RacerEffect_Stop(self->modelEffect);
    self->unk5C4 = 1;
    self->unk5C8 = 0;
}
}
#pragma cplusplus reset
