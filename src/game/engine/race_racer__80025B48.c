/* game/engine/race_racer__80025B48.c: Racer_ctor. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 80025B48 size 0x298 proven: clears the fields of the 0x5CC byte racer, allocates 3 and 5 contact records */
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
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void __construct_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
void *memset(void *dst, s32 value, u32 size);
void *RacerEffect_ctor(void *self);
void *HitRay_ctor(void *self); /* empty constructor of ContactRecord */
RacerView *Racer_ctor(RacerView *self) {
    s32 i, j;

    __construct_array(self->partMtx, (void *)Mtx34_ctor, (void *)Mtx34_dtor, sizeof(MTX34), 5);
    Mtx34_ctor(&self->worldMtx);
    Mtx34_ctor(&self->mtx33C);
    Mtx34_ctor(&self->bodyMtx);
    Mtx34_ctor(&self->headingMtx);
    Mtx34_ctor(&self->mtx3CC);
    Mtx34_ctor(&self->mtx3FC);
    self->controller = NULL;
    self->playerCtrl = NULL;
    self->aiCtrl = NULL;
    self->tutorialCtrl = NULL;
    self->duel = NULL;
    self->monster = NULL;
    self->stage = NULL;
    self->resource = NULL;
    self->bikeModel = NULL;
    self->bikeModel2 = NULL;
    self->riderModel = NULL;
    for (i = 0; i < 2; i++) {
        self->models40[i] = NULL;
        self->models48[i] = NULL;
        self->resources50[i] = NULL;
        self->anmSets58[i] = NULL;
        self->anmSets60[i] = NULL;
        self->anms68[i] = NULL;
        self->resources78[i] = NULL;
        self->models80[i] = NULL;
        for (j = 0; j < 6; j++) {
            self->motions[i][j] = NULL;
        }
        self->motionBlends[i] = NULL;
        self->anmsC0[i] = NULL;
        self->unkDC[i] = 0;
    }
    self->anm70 = NULL;
    for (i = 0; i < 3; i++) {
        self->tireEffects[i] = NULL;
    }
    for (i = 0; i < 7; i++) {
        self->boostEffects[i] = NULL;
    }
    self->bikeParam = NULL;
    self->rigidBody = NULL;
    self->engine = NULL;
    self->frontWheel = NULL;
    self->rearWheel = NULL;
    self->collider = NULL;
    self->collider2 = NULL;
    for (i = 0; i < 5; i++) {
        self->partModels[i] = NULL;
    }
    self->unk18 = 0;
    self->unk34 = -1;
    self->engineSound = 0;
    self->sounds[0] = 0;
    self->sounds[1] = 0;
    self->sounds[2] = 0;
    self->sounds[3] = 0;
    self->sounds[4] = 0;
    self->sounds[5] = 0;
    self->sounds[6] = 0;
    self->steerAngle = 0.0f;
    self->velocity = VEC3(0.0f, 0.0f, 0.0f);
    self->levels[0] = 0;
    self->levels[1] = 0;
    self->levels[2] = 0;
    self->spinning = 0;
    self->spinTimer = 0;
    self->lap = 0;
    self->maxLap = 0;
    self->rank = 0;
    void *effect = operator_new(0x30, 1);
    if (effect != NULL) {
        effect = RacerEffect_ctor(effect);
    }
    self->modelEffect = effect;
    self->contacts = (ContactRecord *)__construct_new_array(operator_new_array(3 * sizeof(ContactRecord) + 0x10, 0),
                                                            (void *)HitRay_ctor, NULL, sizeof(ContactRecord), 3);
    self->contacts2 = (ContactRecord *)__construct_new_array(operator_new_array(5 * sizeof(ContactRecord) + 0x10, 0),
                                                             (void *)HitRay_ctor, NULL, sizeof(ContactRecord), 5);
    memset(self->contacts, 0, 3 * sizeof(ContactRecord));
    memset(self->contacts2, 0, 5 * sizeof(ContactRecord));
    self->retireState = 0;
    self->blendColor = 0;
    return self;
}
}
#pragma cplusplus reset
