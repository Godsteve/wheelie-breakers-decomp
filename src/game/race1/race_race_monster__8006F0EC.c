/* game/race1/race_race_monster__8006F0EC.c: RaceMonster_CreateModels. Belongs to game/race1/race_race_monster.c, kept apart because its declarations differ from its neighbours'. */
/* 8006F0EC size 0x93C proven: loads both detail models, finds Card, Head and Summon parts by name */
#include "wb/race1.h"

#pragma use_lmw_stmw off
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct RaceMtx { f32 m[3][4]; };
typedef struct RacerView {
    u8 unk0[0x2C];
    s32 racerNo; /* 0x2C */
    u8 unk30[0x3FC];
    VEC3 pos; /* 0x42C */
    VEC3 speed; /* 0x438 */
} RacerView;
/* card record of a monster */
typedef struct MonsterCard {
    u8 unk0[0x6];
    s16 life; /* 0x6 */
    s16 attack; /* 0x8 */
    s16 defense; /* 0xA */
} MonsterCard;
/* RaceMonster with vector fields */
typedef struct MonsterVec {
    void *modelBuffer[2][2]; /* 0x0 detail level, buffer */
    s32 modelBufferSize[2]; /* 0x10 */
    s32 bufferNo; /* 0x18 */
    void *res; /* 0x1C RaceResource */
    void *monsterInfo; /* 0x20 MonsterInfo */
    void *race; /* 0x24 RaceManager */
    void *duel; /* 0x28 RacerDuel */
    RacerView *racer; /* 0x2C */
    u8 unk30[0x4];
    void *modelGroup[2]; /* 0x34 ModelGroup */
    void *resource[2]; /* 0x3C G3dResource */
    void *bodyModel[2]; /* 0x44 Model */
    void *bodyMotion[2][4]; /* 0x4C Motion */
    void *bodyBlend[2]; /* 0x6C AnmBlend */
    void *cardModel[2]; /* 0x74 Model, effect model */
    void *cardMotion[2][4]; /* 0x7C */
    void *cardBlend[2]; /* 0x9C */
    void *anmSet[2]; /* 0xA4 AnmSet */
    s32 effectNode[26]; /* 0xAC node ids of the effect positions, 0 not found */
    s32 prevAnim; /* 0x114 */
    s32 anim; /* 0x118 0 summon, 1 idle, 2 attack, 3 destroy */
    s32 blendFrames; /* 0x11C */
    MonsterCard *card; /* 0x120 */
    VEC3 summonPos; /* 0x124 */
    VEC3 center; /* 0x130 */
    f32 radius; /* 0x13C */
    RaceMtx mtx; /* 0x140 */
    VEC3 pos; /* 0x170 */
    VEC3 speed; /* 0x17C */
    f32 dt; /* 0x188 */
    s32 cardId; /* 0x18C -1 none */
    s32 prevCardId; /* 0x190 */
    u32 flags; /* 0x194 8 destroy asked, 0x10 synchro */
    u8 unk198[0x4];
    s16 life; /* 0x19C */
    s16 maxLife; /* 0x19E */
    s32 attack; /* 0x1A0 */
    s32 attackShown; /* 0x1A4 */
    s32 defense; /* 0x1A8 */
    s32 defenseShown; /* 0x1AC */
    s16 lastDamage; /* 0x1B0 */
    u8 unk1B2[0x2];
    void *actionA; /* 0x1B4 MonsterAction */
    void *actionB; /* 0x1B8 MonsterAction */
    void *action; /* 0x1BC current */
    void *prevAction; /* 0x1C0 */
    u8 unk1C4;
    u8 unk1C5;
    u8 alpha; /* 0x1C6 */
    u8 unk1C7[0x11];
    u8 flag1D8; /* 0x1D8 */
    u8 unk1D9[0x3];
    s32 state; /* 0x1DC 2 summon */
} MonsterVec;

/* nw4r handles: one pointer each */
typedef struct ResMdlData {
    u8 unk0[0x48];
    s32 nameOffset; /* 0x48 */
} ResMdlData;
typedef struct ResAnmData {
    u8 unk0[0x18];
    s32 nameOffset; /* 0x18 */
} ResAnmData;
typedef struct ResNodeData {
    u8 unk0[0xC];
    s32 id; /* 0xC */
    u8 unk10[0x10];
    VEC3 scale; /* 0x20 */
    u8 unk2C[0xC];
    VEC3 trans; /* 0x38 */
} ResNodeData;
struct ResMdl { ResMdlData *data; };
struct ResAnmChr { ResAnmData *data; };
struct ResNode { ResNodeData *data; };

extern void *gCardInfo;
extern const char sMonsterAnimNames[8][0x20];
extern const char lbl_8024EF48[26][0x20]; /* node names of the effect positions */
extern const char lbl_8024F288[]; /* "Card", at 5 "Eff", at 9 the name of the node in the middle of the monster */
/* texts of the inlined nw4r accessors: file, format, class, function */
extern const char lbl_80267AE0[];
extern const char lbl_80267AC4[];
extern const char lbl_80267AB8[];
extern const char lbl_803B11F8[4];
extern const char lbl_80267BE0[];
extern const char lbl_80267BC0[];
extern const char lbl_803B11A4[7];
extern const char lbl_803B1200[4];
extern const char lbl_80267C48[];
extern const char lbl_80267C2C[];
extern const char lbl_803B11B0[8];
extern const char lbl_803B11FC[4];
extern const char lbl_80267C80[];
extern const char lbl_80267C60[]; /* "NW4R:Failed assertion IsValid()" */

void *operator_new(u32 size, s32 heap);
void *memcpy(void *dst, const void *src, u32 size);
u32 strlen(const char *str);
s32 strcmp(const char *a, const char *b);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, s32 line, const char *format, ...);
MonsterCard *CardInfo_GetMonster(void *cardInfo, s32 cardId);
void *RaceResource_GetMonsterModel(void *self, s32 monster, s32 level);
s32 RaceResource_GetMonsterModelSize(void *self, s32 monster, s32 level);
void *RaceResource_GetMonsterTexture(void *self, s32 monster, s32 level);
void *G3dResource_ctor(void *self, void *file);
s32 G3dResource_GetResMdlNumEntries(void *self);
ResMdlData *G3dResource_GetResMdlByIndex(void *self, s32 index);
s32 G3dResource_GetResAnmChrNumEntries(void *self);
ResAnmData *G3dResource_GetResAnmChrByIndex(void *self, s32 index);
void *ModelGroup_ctor(void *group, s32 capacity);
void ModelGroup_Add(void *group, void *model);
void ModelGroup_SetLODFunc(void *group, s32 (*func)(void *node));
s32 RaceMonster_LodCallback(void *node);
void *Model_ctorRes(void *self, void *res, s32 index);
void Model_BindAllTextures(void *self, void *res);
s32 Model_SetOutlineIds(void *self, s32 id);
void Model_SetAnim(void *self, void *anmObj);
s32 Model_FindNode(void *self, const char *name, ResNode *node);
void *Motion_ctorRes(void *self, void *resource, void *model, s32 index, s32 attach);
void *Motion_GetAnmObj(void *self);
void Motion_Restart(void *self);
void *AnmBlend_ctor(void *self, void *model, s32 kind, s32 count);
s32 AnmBlend_Add(void *self, void *anmObj);
void AnmBlend_SetWeight(void *self, s32 slot, f32 weight);
void *AnmBlend_GetObj(void *self);
void *AnmSet_ctorSharedName(void *self, void *res, void *model, const char *name, s32 loop);
void RaceMonster_UpdateAnimBlend(MonsterVec *self);
void RaceMonster_UpdateMatrix(MonsterVec *self, s32 paused);
void *MonsterInfo_FindAction(void *info, s16 cardId, s32 kind);
void MonsterAction_SetAction(void *self, void *entry);
void MonsterAction_SetCenter(void *self, VEC3 center, f32 radius);
void MonsterAction_Start(void *self);
void Mtx34_Identity(RaceMtx *mtx);
s32 RaceManager_IsSummonCameraEnabled(void *self);
void RaceManager_StartSummonCamera(void *self, s32 racerNo, s32 cardId);
void Racer_SetTemporaryAI(void *self, s32 on);
}

static inline const char *ResMdl_GetName(ResMdl mdl) {
    if (mdl.data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267BE0, 0x72, lbl_80267BC0, lbl_803B11A4, lbl_803B1200);
    }
    const char *name = (const char *)mdl.data;
    s32 offset = mdl.data->nameOffset;
    if (offset != 0) {
        name = name + offset;
    } else {
        name = NULL;
    }
    return name;
}
static inline const char *ResAnmChr_GetName(ResAnmChr anm) {
    if (anm.data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267AE0, 0x27, lbl_80267AC4, lbl_80267AB8, lbl_803B11F8);
    }
    const char *name = (const char *)anm.data;
    s32 offset = anm.data->nameOffset;
    if (offset != 0) {
        name = name + offset;
    } else {
        name = NULL;
    }
    return name;
}
static inline ResNodeData *ResNode_Ref(const ResNode *node) {
    if (node->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 44, lbl_80267C2C, lbl_803B11B0, lbl_803B11FC);
    }
    return node->data;
}
static inline s32 ResNode_GetId(const ResNode *node) {
    if (node->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C80, 0x38, lbl_80267C60);
    }
    return node->data != NULL ? node->data->id : 0;
}
static inline VEC3 Racer_GetPos(const RacerView *racer) { return racer->pos; }
static inline VEC3 Racer_GetSpeed(const RacerView *racer) { return racer->speed; }

/* last length characters of a name */
static inline const char *EndOf(const char *name, s32 length) {
    s32 start = strlen(name) - length;
    return name + start;
}

/* starts a motion on both detail models */
static inline void ChangeAnim(MonsterVec *self, s32 anim, s32 blendFrames) {
    self->blendFrames = blendFrames;
    if (self->anim < 0) {
        self->blendFrames = 0;
    }
    self->prevAnim = self->anim;
    self->anim = anim;
    if (self->modelGroup[0] != NULL) {
        for (s32 i = 0; i < 2; i++) {
            Motion_Restart(self->bodyMotion[i][self->anim]);
            if (self->cardMotion[i][self->anim] != NULL) {
                Motion_Restart(self->cardMotion[i][self->anim]);
            }
        }
        RaceMonster_UpdateAnimBlend(self);
    }
}
/* looks up the node of every effect position */
static inline void FindEffectNodes(MonsterVec *self) {
    for (s32 i = 0; i < 26; i++) {
        ResNode node;
        node.data = NULL;
        if (Model_FindNode(self->bodyModel[0], lbl_8024EF48[i], &node)) {
            self->effectNode[i] = ResNode_GetId(&node);
        } else {
            self->effectNode[i] = 0;
        }
    }
}

/* builds both detail models with their motions and starts the summon scene */
extern "C" void RaceMonster_CreateModels(MonsterVec *self) {
    ResNode node;
    void *texture;
    void *file;
    const char *modelName;
    void *obj;
    s32 kind;

    self->card = CardInfo_GetMonster(gCardInfo, self->cardId);
    obj = operator_new(0x38, 1);
    if (obj != NULL) {
        obj = ModelGroup_ctor(obj, 2);
    }
    self->modelGroup[0] = obj;
    obj = operator_new(0x38, 1);
    if (obj != NULL) {
        obj = ModelGroup_ctor(obj, 2);
    }
    self->modelGroup[1] = obj;
    for (s32 i = 0; i < 2; i++) {
        file = RaceResource_GetMonsterModel(self->res, self->cardId, i);
        memcpy(self->modelBuffer[i][self->bufferNo], file, RaceResource_GetMonsterModelSize(self->res, self->cardId, i));
        s32 bodyNo = 0;
        s32 effectNo = -1;
        obj = operator_new(4, 1);
        if (obj != NULL) {
            obj = G3dResource_ctor(obj, self->modelBuffer[i][self->bufferNo]);
        }
        self->resource[i] = obj;
        s32 modelCount = G3dResource_GetResMdlNumEntries(self->resource[i]);
        for (s32 j = 0; j < modelCount; j++) {
            ResMdl mdl;
            mdl.data = G3dResource_GetResMdlByIndex(self->resource[i], j);
            modelName = ResMdl_GetName(mdl);
            if (strcmp(EndOf(modelName, 4), &lbl_8024F288[0]) == 0) {
                continue;
            }
            bool isEffect = strcmp(EndOf(modelName, 3), &lbl_8024F288[5]) == 0;
            if (isEffect) {
                effectNo = j;
            }
            if (!isEffect) {
                bodyNo = j;
            }
        }
        texture = RaceResource_GetMonsterTexture(self->res, self->cardId, i);
        if (texture == NULL) {
            texture = RaceResource_GetMonsterTexture(self->res, self->cardId, 0);
        }
        obj = operator_new(0x34, 1);
        if (obj != NULL) {
            obj = Model_ctorRes(obj, self->resource[i], bodyNo);
        }
        self->bodyModel[i] = obj;
        Model_BindAllTextures(self->bodyModel[i], texture);
        Model_SetOutlineIds(self->bodyModel[i], 0);
        if (effectNo >= 0) {
            obj = operator_new(0x34, 1);
            if (obj != NULL) {
                obj = Model_ctorRes(obj, self->resource[i], effectNo);
            }
            self->cardModel[i] = obj;
            Model_BindAllTextures(self->cardModel[i], texture);
        }
        s32 motionCount = G3dResource_GetResAnmChrNumEntries(self->resource[i]);
        for (s32 q = 0; q < motionCount; q++) {
            ResAnmChr anm;
            anm.data = G3dResource_GetResAnmChrByIndex(self->resource[i], q);
            const char *name = ResAnmChr_GetName(anm);
            s32 length = strlen(name);
            for (s32 k = 0; k < 8; k++) {
                s32 endLength = strlen(sMonsterAnimNames[k]);
                if (length >= endLength && strcmp(&name[length - endLength], sMonsterAnimNames[k]) == 0) {
                    if (k < 4) {
                        obj = operator_new(0x14, 1);
                        if (obj != NULL) {
                            obj = Motion_ctorRes(obj, self->resource[i], self->bodyModel[i], q, 0);
                        }
                        self->bodyMotion[i][k] = obj;
                    } else if (self->cardModel[i] != NULL) {
                        obj = operator_new(0x14, 1);
                        if (obj != NULL) {
                            obj = Motion_ctorRes(obj, self->resource[i], self->cardModel[i], q, 0);
                        }
                        self->cardMotion[i][k - 4] = obj;
                    }
                    break;
                }
            }
        }
        obj = operator_new(0x24, 1);
        if (obj != NULL) {
            obj = AnmBlend_ctor(obj, self->bodyModel[i], 0, 4);
        }
        self->bodyBlend[i] = obj;
        for (s32 j = 0; j < 4; j++) {
            AnmBlend_Add(self->bodyBlend[i], Motion_GetAnmObj(self->bodyMotion[i][j]));
            AnmBlend_SetWeight(self->bodyBlend[i], j, 0.0f);
        }
        Model_SetAnim(self->bodyModel[i], AnmBlend_GetObj(self->bodyBlend[i]));
        if (self->cardModel[i] != NULL) {
            obj = operator_new(0x24, 1);
            if (obj != NULL) {
                obj = AnmBlend_ctor(obj, self->cardModel[i], 0, 4);
            }
            self->cardBlend[i] = obj;
            for (s32 j = 0; j < 4; j++) {
                AnmBlend_Add(self->cardBlend[i], Motion_GetAnmObj(self->cardMotion[i][j]));
                AnmBlend_SetWeight(self->cardBlend[i], j, 0.0f);
            }
            Model_SetAnim(self->cardModel[i], AnmBlend_GetObj(self->cardBlend[i]));
            ResMdl mdl;
            mdl.data = G3dResource_GetResMdlByIndex(self->resource[i], effectNo);
            const char *name = ResMdl_GetName(mdl);
            obj = operator_new(0x28, 1);
            if (obj != NULL) {
                obj = AnmSet_ctorSharedName(obj, self->resource[i], self->cardModel[i], name, 1);
            }
            self->anmSet[i] = obj;
        }
        ModelGroup_Add(self->modelGroup[0], self->bodyModel[i]);
        if (self->cardModel[i] != NULL) {
            ModelGroup_Add(self->modelGroup[1], self->cardModel[i]);
        }
    }
    ModelGroup_SetLODFunc(self->modelGroup[0], RaceMonster_LodCallback);
    ModelGroup_SetLODFunc(self->modelGroup[1], RaceMonster_LodCallback);
    FindEffectNodes(self);
    self->alpha = 255;
    self->unk1C4 = 0;
    self->unk1C5 = 0;
    self->flag1D8 = 0;
    if (self->bufferNo == 0) {
        self->bufferNo = 1;
    } else {
        self->bufferNo = 0;
    }
    self->anim = -1;
    ChangeAnim(self, 0, 0);
    kind = 0;
    if (self->flags & 0x10) {
        kind = 1;
    }
    self->prevAction = NULL;
    self->action = self->actionA;
    MonsterAction_SetAction(self->action, MonsterInfo_FindAction(self->monsterInfo, self->cardId, kind));
    MonsterAction_SetCenter(self->action, self->center, self->radius);
    MonsterAction_Start(self->action);
    Mtx34_Identity(&self->mtx);
    node.data = NULL;
    if (Model_FindNode(self->bodyModel[0], &lbl_8024F288[9], &node)) {
        f32 modelScale = 0.1f;
        self->center = ResNode_Ref(&node)->trans * modelScale;
        VEC3 scale = ResNode_Ref(&node)->scale;
        self->radius = 0.1f * scale.x;
    } else {
        self->center = VEC3(0.0f, 0.0f, 0.0f);
        self->radius = 1.0f;
    }
    self->state = 2;
    self->life = self->card->life;
    self->attackShown = self->attack = self->card->attack;
    self->defenseShown = self->defense = self->card->defense;
    self->maxLife = self->life;
    self->pos = Racer_GetPos(self->racer);
    self->speed = Racer_GetSpeed(self->racer);
    RaceMonster_UpdateMatrix(self, 1);
    if (RaceManager_IsSummonCameraEnabled(self->race)) {
        RaceManager_StartSummonCamera(self->race, self->racer->racerNo, self->cardId);
        Racer_SetTemporaryAI(self->racer, 1);
    }
}
#pragma cplusplus reset
