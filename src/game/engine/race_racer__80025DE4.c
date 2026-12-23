/* game/engine/race_racer__80025DE4.c: Racer_dtor. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 80025DE4 size 0x488 proven: deletes models, motions and controllers */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
struct ContactRecord { u8 unk0[0x48]; };
struct RacerView {
    void *controller; /* 0x000 */
    void *playerCtrl; /* 0x004 */
    void *aiCtrl; /* 0x008 */
    void *tutorialCtrl; /* 0x00C */
    void *duel; /* 0x010 */
    void *monster; /* 0x014 */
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
    u8 unkC8[0x14];
    s32 unkDC[2]; /* 0x0DC */
    u8 unkE4[0x94];
    void *partModels[5]; /* 0x178, Model */
    MTX34 partMtx[5]; /* 0x18C */
    s16 tireEffectType[3]; /* 0x27C */
    void *tireEffects[3]; /* 0x284, Effect */
    s32 tireEffectTime[3]; /* 0x290 */
    void *boostEffects[7]; /* 0x29C, Effect */
    u8 unk2B8[0x54];
    MTX34 worldMtx; /* 0x30C */
    MTX34 mtx33C; /* 0x33C */
    MTX34 bodyMtx; /* 0x36C */
    MTX34 headingMtx; /* 0x39C */
    MTX34 mtx3CC; /* 0x3CC */
    MTX34 mtx3FC; /* 0x3FC */
    VEC3 pos; /* 0x42C */
    VEC3 velocity; /* 0x438 */
    u8 unk444[0x30];
    u8 blendColor; /* 0x474 */
    u8 unk475[0x1B];
    f32 steerAngle; /* 0x490 */
    u8 unk494[0x34];
    void *modelParam; /* 0x4C8 */
    void *bikeParam; /* 0x4CC */
    void *rigidBody; /* 0x4D0 */
    void *engine; /* 0x4D4 */
    void *frontWheel; /* 0x4D8 */
    void *rearWheel; /* 0x4DC */
    f32 tilt; /* 0x4E0 */
    void *collider; /* 0x4E4 */
    void *collider2; /* 0x4E8 */
    ContactRecord *contacts; /* 0x4EC, 3 records */
    ContactRecord *contacts2; /* 0x4F0, 5 records */
    s32 levels[3]; /* 0x4F4, speed, acceleration, handling */
    u8 unk500[0x4];
    s32 rank; /* 0x504 */
    u8 unk508[0xA];
    s16 lap; /* 0x512 */
    s16 maxLap; /* 0x514 */
    u8 unk516[0x12];
    s32 engineSound; /* 0x528 */
    u8 unk52C[0x18];
    s32 sounds[7]; /* 0x544 */
    u8 unk560[0x1C];
    void *modelEffect; /* 0x57C, RacerEffect */
    u8 spinning; /* 0x580 */
    s32 spinTimer; /* 0x584 */
    u8 unk588[0x34];
    s32 retireState; /* 0x5BC */
};
void Mtx34_ctor(MTX34 *self);
void Mtx34_dtor(MTX34 *self, s16 inCharge);
void *ModelGroup_dtor(void *self, s16 inCharge);
void *Model_dtor(void *self, s16 inCharge);
void *G3dResource_dtor(void *self, s16 inCharge);
void *AnmSet_dtor(void *self, s16 inCharge);
void *Anm_dtor(void *self, s16 inCharge);
void *Motion_dtor(void *self, s16 inCharge);
void *AnmBlend_dtor(void *self, s16 inCharge);
void CRaceBikeCtrlBase_dtor(void *self, s16 inCharge);
void CRaceTutorialCtrl_dtor(void *self, s16 inCharge);
void *RacerDuel_dtor(void *self, s16 inCharge);
void *RaceMonster_dtor(void *self, s16 inCharge);
void RigidBody_dtor(void *self, s16 inCharge);
void BikeEngine_dtor(void *self, s16 inCharge);
void BikeWheel_dtor(void *self, s16 inCharge);
void BikeCollider_dtor(void *self, s16 inCharge);
void *Effect_dtor(void *self, s16 inCharge);
void RacerEffect_dtor(void *self, s16 inCharge);
void operator_delete_array(void *block);
void __dl__FPv(void *block);
void __destroy_arr(void *array, void *dtor, u32 size, u32 count);
/* Destructor of a racer: frees all models, animations, controllers, physics parts and effects it owns. The
 * object itself is freed when inCharge is above 0. */
RacerView *Racer_dtor(RacerView *self, s16 inCharge) {
    if (self != NULL) {
        /* Bike and rider models. */
        if (self->bikeModel != NULL) {
            ModelGroup_dtor(self->bikeModel, 1);
            self->bikeModel = NULL;
        }
        if (self->bikeModel2 != NULL) {
            ModelGroup_dtor(self->bikeModel2, 1);
            self->bikeModel2 = NULL;
        }
        if (self->riderModel != NULL) {
            ModelGroup_dtor(self->riderModel, 1);
            self->riderModel = NULL;
        }
        /* Things that exist twice: models, resources, animations and motions. */
        for (s32 i = 0; i < 2; i++) {
            if (self->models40[i] != NULL) {
                Model_dtor(self->models40[i], 1);
                self->models40[i] = NULL;
            }
            if (self->models48[i] != NULL) {
                Model_dtor(self->models48[i], 1);
                self->models48[i] = NULL;
            }
            if (self->resources50[i] != NULL) {
                G3dResource_dtor(self->resources50[i], 1);
                self->resources50[i] = NULL;
            }
            if (self->anmSets58[i] != NULL) {
                AnmSet_dtor(self->anmSets58[i], 1);
                self->anmSets58[i] = NULL;
            }
            if (self->anmSets60[i] != NULL) {
                AnmSet_dtor(self->anmSets60[i], 1);
                self->anmSets60[i] = NULL;
            }
            if (self->anms68[i] != NULL) {
                Anm_dtor(self->anms68[i], 1);
                self->anms68[i] = NULL;
            }
            if (self->resources78[i] != NULL) {
                G3dResource_dtor(self->resources78[i], 1);
                self->resources78[i] = NULL;
            }
            if (self->models80[i] != NULL) {
                Model_dtor(self->models80[i], 1);
                self->models80[i] = NULL;
            }
            for (s32 j = 0; j < 6; j++) {
                if (self->motions[i][j] != NULL) {
                    Motion_dtor(self->motions[i][j], 1);
                    self->motions[i][j] = NULL;
                }
            }
            if (self->motionBlends[i] != NULL) {
                AnmBlend_dtor(self->motionBlends[i], 1);
                self->motionBlends[i] = NULL;
            }
            if (self->anmsC0[i] != NULL) {
                Anm_dtor(self->anmsC0[i], 1);
                self->anmsC0[i] = NULL;
            }
        }
        if (self->anm70 != NULL) {
            Anm_dtor(self->anm70, 1);
            self->anm70 = NULL;
        }
        /* The three controllers: player, computer and tutorial. */
        if (self->playerCtrl != NULL) {
            CRaceBikeCtrlBase_dtor(self->playerCtrl, 1);
            self->playerCtrl = NULL;
        }
        if (self->aiCtrl != NULL) {
            CRaceBikeCtrlBase_dtor(self->aiCtrl, 1);
            self->aiCtrl = NULL;
        }
        if (self->tutorialCtrl != NULL) {
            CRaceTutorialCtrl_dtor(self->tutorialCtrl, 1);
            self->tutorialCtrl = NULL;
        }
        /* Card game state and field monster. */
        if (self->duel != NULL) {
            RacerDuel_dtor(self->duel, 1);
            self->duel = NULL;
        }
        if (self->monster != NULL) {
            RaceMonster_dtor(self->monster, 1);
            self->monster = NULL;
        }
        /* Physics: body, engine, two wheels and two collision shapes. */
        if (self->rigidBody != NULL) {
            RigidBody_dtor(self->rigidBody, 1);
            self->rigidBody = NULL;
        }
        if (self->engine != NULL) {
            BikeEngine_dtor(self->engine, 1);
            self->engine = NULL;
        }
        if (self->frontWheel != NULL) {
            BikeWheel_dtor(self->frontWheel, 1);
            self->frontWheel = NULL;
        }
        if (self->rearWheel != NULL) {
            BikeWheel_dtor(self->rearWheel, 1);
            self->rearWheel = NULL;
        }
        if (self->collider != NULL) {
            BikeCollider_dtor(self->collider, 1);
            self->collider = NULL;
        }
        if (self->collider2 != NULL) {
            BikeCollider_dtor(self->collider2, 1);
            self->collider2 = NULL;
        }
        /* Part models, tyre effects and boost effects. */
        for (s32 j = 0; j < 5; j++) {
            if (self->partModels[j] != NULL) {
                Model_dtor(self->partModels[j], 1);
                self->partModels[j] = NULL;
            }
        }
        for (s32 j = 0; j < 3; j++) {
            if (self->tireEffects[j] != NULL) {
                Effect_dtor(self->tireEffects[j], 1);
                self->tireEffects[j] = NULL;
            }
        }
        for (s32 j = 0; j < 7; j++) {
            if (self->boostEffects[j] != NULL) {
                Effect_dtor(self->boostEffects[j], 1);
                self->boostEffects[j] = NULL;
            }
        }
        if (self->modelEffect != NULL) {
            RacerEffect_dtor(self->modelEffect, 1);
            self->modelEffect = NULL;
        }
        /* Arrays made with new[] have a 16 byte header in front, so the real start is 0x10 bytes earlier. */
        if (self->contacts != NULL) {
            if (self->contacts != NULL) {
                operator_delete_array((u8 *)self->contacts - 0x10);
            }
            self->contacts = NULL;
        }
        if (self->contacts2 != NULL) {
            if (self->contacts2 != NULL) {
                operator_delete_array((u8 *)self->contacts2 - 0x10);
            }
            self->contacts2 = NULL;
        }
        /* The matrix members, in reverse order of their construction. */
        Mtx34_dtor(&self->mtx3FC, -1);
        Mtx34_dtor(&self->mtx3CC, -1);
        Mtx34_dtor(&self->headingMtx, -1);
        Mtx34_dtor(&self->bodyMtx, -1);
        Mtx34_dtor(&self->mtx33C, -1);
        Mtx34_dtor(&self->worldMtx, -1);
        __destroy_arr(self->partMtx, (void *)Mtx34_dtor, sizeof(MTX34), 5);
        if (inCharge > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
}
#pragma cplusplus reset
