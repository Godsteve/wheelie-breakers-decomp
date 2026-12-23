/* game/race2/race_monster_action__80099B54.c: MonsterAction_CalcEffects. Belongs to game/race2/race_monster_action.c, kept apart because its declarations differ from its neighbours'. */
/* 80099B54 size 0x380 proven: effect scale, position, rotation from model matrix */
#include "wb/race2.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3e.h"
extern "C" {
struct Mtx34 {
    Mtx34() {}
    f32 m[3][4];
};
void Mtx34_ctor(Mtx34 *mtx);
void Mtx34_dtor(Mtx34 *mtx, s16 inCharge);
void Mtx34_Translate(Mtx34 *mtx, const VEC3 *offset);
VEC3 Mtx34_GetTrans(Mtx34 *mtx);
void Effect_SetScale(void *effect, VEC3 scale);
void Effect_SetPos(void *effect, VEC3 pos);
void Effect_SetRot(void *effect, VEC3 rot);
void Effect_Update(void *effect);
struct ActionRecord {
    u8 unk0[0x4];
    s16 lastFrame; /* 0x4 */
    u8 unk6[0x9A];
    s16 effectIndex[2]; /* 0xA0 -1 none */
    s16 effectBone[2]; /* 0xA4 number of the bone + 1, otherwise the monster itself */
    s16 effectStart[2][10]; /* 0xA8 */
    VEC3 effectOffset[2]; /* 0xD0 */
    f32 effectScale[2]; /* 0xE8 in tenths */
    s16 modelIndex; /* 0xF0 -1 none */
    s16 modelBone; /* 0xF2 */
    s16 modelStart; /* 0xF4 */
    u8 unkF6[0xE];
    f32 modelScale; /* 0x104 in tenths */
};
struct ActionView {
    void *files; /* 0x0 RaceFiles */
    ActionRecord *record; /* 0x4 */
    void *effect[2]; /* 0x8 */
    void *model; /* 0x10 */
    AnmSet *anmSet; /* 0x14 */
    Mtx34 mtx; /* 0x18 of the model */
    s32 frame; /* 0x48 */
    u8 unk4C[0x10];
    u8 effectOn[2]; /* 0x5C */
};
struct MonsterModel {
    void *res; /* 0x0 */
    void *scnMdl; /* 0x4 nw4r ScnMdlSimple */
};
extern void *g_sceneManager;
void *SceneManager_GetLayer(void *self, s32 layer);
void Mtx34_Scale(Mtx34 *mtx, const VEC3 &scale);
s32 GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(void *scnMdl, Mtx34 *mtx, s32 type, u32 node);

/* Puts the two particle effects and the extra model at their place on the monster. */
void MonsterAction_CalcEffects(ActionView *self, Mtx34 *monsterMtx, MonsterModel *monster, const u32 *boneNodes) {
    for (s32 i = 0; i < 2; i++) {
        if (self->effectOn[i] && self->effect[i] != NULL) {
            Mtx34 mtx;
            Mtx34_ctor(&mtx);
            s32 isOk = 1;
            s32 bone = self->record->effectBone[i];
            if (bone > 0 && bone < 26) {
                isOk = GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(monster->scnMdl, &mtx, 1, boneNodes[bone - 1]);
            } else {
                mtx = *monsterMtx;
            }
            if (isOk) {
                Mtx34_Translate(&mtx, &self->record->effectOffset[i]);
                f32 scale = 0.1f * self->record->effectScale[i];
                Effect_SetScale(self->effect[i], VEC3(scale, scale, scale));
                VEC3 pos = Mtx34_GetTrans(&mtx);
                pos /= scale;
                Effect_SetPos(self->effect[i], pos);
                Effect_SetRot(self->effect[i], VEC3(0.0f, Atan2Rad(mtx.m[0][2], mtx.m[2][2]), 0.0f));
                Effect_Update(self->effect[i]);
            }
            Mtx34_dtor(&mtx, -1);
        }
    }
    if (self->model != NULL && self->frame >= self->record->modelStart) {
        s32 bone = self->record->modelBone;
        s32 isOk = 1;
        if (bone > 0 && bone < 26) {
            isOk = GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(monster->scnMdl, &self->mtx, 1, boneNodes[bone - 1]);
        } else {
            self->mtx = *monsterMtx;
        }
        if (isOk) {
            SceneManager_GetLayer(g_sceneManager, 20);
            f32 scale = 0.1f * self->record->modelScale;
            Mtx34_Scale(&self->mtx, VEC3(scale, scale, scale));
        }
    }
}
}
#pragma cplusplus reset
