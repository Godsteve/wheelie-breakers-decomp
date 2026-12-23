/* game/race1/race_race_ai_ctrl.c  0x80054F0C-0x80055298. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

s32 AICardData_GetPriority(s32 arg0, s32 arg1);
s32 AIDifficulty_GetRecord(s32 arg0, s32 arg1);
void AIPriority_SetOwner(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void CRaceAICtrl_Init(void);
void CRaceAICtrl_Setup(CRaceAICtrl *self, s32 arg1, void *arg2, void *arg3, s32 arg4, void *arg5, s32 arg6);
void CRaceAICtrl_Update(CRaceAICtrl *self, s32 arg1, s32 arg2, s32 arg3);
void CRaceAICtrl_UpdateCards(CRaceAICtrl *self, s32 arg1, s32 arg2, s32 arg3);
void CRaceAICtrl_UpdateDrive(CRaceAICtrl *self, s32 arg1, s32 arg2, s32 arg3);
CRaceAICtrl *CRaceAICtrl_ctor(CRaceAICtrl *self);
extern void *CRaceAICtrl_vtable[];
void CRaceBikeCtrlBase_ctor(CRaceBikeCtrlBase *self);
f32 Racer_GetMaxSpeed(void *arg0);
void Racer_SetAccelLevel(void *arg0, s32 arg1);
void Racer_SetHandlingLevel(void *arg0, s32 arg1);
void Racer_SetSpeedLevel(void *arg0, s32 arg1);

/* 80054F0C size 0x48 proven: stores vtable 802682E0 whose RTTI name is CRaceAICtrl */
/* Constructor of the controller for computer racers. */
CRaceAICtrl *CRaceAICtrl_ctor(CRaceAICtrl *self) {
    CRaceBikeCtrlBase_ctor((CRaceBikeCtrlBase *)self);
    self->vtable = CRaceAICtrl_vtable;
    self->lane = 0;
    self->racerNo = 0;
    return self;
}

/* 80054F54 size 0x4 likely: empty | live: ran only where expected */
void CRaceAICtrl_Init(void) {

}

/* 80054F58 size 0x144 likely: stores race, stage, paths and AI data | live: ran only where expected */
void CRaceAICtrl_Setup(CRaceAICtrl *self, s32 arg1, void *arg2, void *arg3, s32 arg4, void *arg5, s32 arg6) {
    s32 temp_r3_2;
    void *temp_r3;
    void *temp_r3_3;

    self->stage = (Stage *) arg3;
    self->lane = arg4;
    self->path = M2C_FIELD(M2C_FIELD(arg3, void **, 0x438), s32 *, 8) + (arg4 * 0xC);
    self->outlineLeft = M2C_FIELD(M2C_FIELD(arg3, void **, 0x43C), StagePathCurve **, 8);
    self->outlineRight = M2C_FIELD(M2C_FIELD(arg3, void **, 0x440), StagePathCurve **, 8);
    self->racerNo = arg6;
    M2C_FIELD(self, void **, 0x190) = arg5;
    self->difficultySet = NULL;
    M2C_FIELD(self, s32 *, 0x194) = 0;
    self->aiCard = NULL;
    if (arg1 == 0) {
        temp_r3 = AIDifficulty_GetRecord(M2C_FIELD(arg5, s32 *, 4), M2C_FIELD(arg2, s32 *, 0x2C));
        self->difficultySet = temp_r3;
        if (temp_r3 != NULL) {
            Racer_SetSpeedLevel(arg2, M2C_FIELD(temp_r3, s16 *, 4) + M2C_FIELD(temp_r3, s16 *, 2));
            Racer_SetAccelLevel(arg2, (s32) M2C_FIELD(self->difficultySet, s16 *, 6));
            Racer_SetHandlingLevel(arg2, (s32) M2C_FIELD(self->difficultySet, s16 *, 8));
        }
        temp_r3_2 = M2C_FIELD(arg5, s32 *, 0);
        M2C_FIELD(self, s32 *, 0x194) = temp_r3_2;
        if (temp_r3_2 != 0) {
            temp_r3_3 = AICardData_GetPriority(temp_r3_2, arg6);
            self->aiCard = temp_r3_3;
            if (temp_r3_3 != NULL) {
                AIPriority_SetOwner(temp_r3_3, (s32) self->race, (s32) self->path, (s32) self->outlineLeft, (s32) self->outlineRight);
            }
        }
    }
    M2C_FIELD(self, f32 *, 0x104) = Racer_GetMaxSpeed(arg2);
    self->courseWidth = M2C_FIELD(arg2, f32 *, 0x2D4);
    M2C_FIELD(self, f32 *, 0x30) = 10.0f;
}

/* 8005509C size 0x198 proven: first virtual function in the CRaceAICtrl vtable */
/* CRaceAICtrl with the fields found so far */
typedef struct CRaceAICtrlEx {
    void **vtable; /* 0x0 */
    void *race; /* 0x4 RaceManager */
    void *racer; /* 0x8 Racer */
    Stage *stage; /* 0xC */
    StagePathCurve *path; /* 0x10 */
    StagePathCurve *outlineLeft; /* 0x14 */
    StagePathCurve *outlineRight; /* 0x18 */
    s32 lane; /* 0x1C */
    u8 autoDrive; /* 0x20 */
    u8 temporary; /* 0x21 */
    u8 unk22[0x2];
    f32 lanePos; /* 0x24 */
    f32 unk28; /* 0x28 */
    f32 ownRadius; /* 0x2C, radius of the own bike */
    f32 unk30; /* 0x30 */
    f32 steer; /* 0x34 */
    f32 steerPart[3]; /* 0x38 */
    f32 throttle; /* 0x44 */
    u8 unk48; /* 0x48 */
    u8 unk49; /* 0x49 */
    u8 unk4A; /* 0x4A */
    u8 unk4B;
    RaceVec3 pos; /* 0x4C */
    RaceVec3 prevPos; /* 0x58 */
    f32 unk64[3][4]; /* 0x64 */
    RaceVec3 moveDir; /* 0x94 */
    RaceVec3 unkA0; /* 0xA0 */
    RaceVec3 facing; /* 0xAC */
    u8 unkB8[0x3C];
    s32 segment; /* 0xF4 -1 unknown */
    f32 unkF8[4]; /* 0xF8 */
    f32 speed; /* 0x108 */
    f32 prevSpeed; /* 0x10C */
    f32 unk110; /* 0x110 */
    f32 unk114; /* 0x114 */
    f32 radius; /* 0x118 */
    f32 turnRate; /* 0x11C */
    u8 unk120[0x18];
    f32 unk138; /* 0x138 */
    f32 unk13C; /* 0x13C */
    f32 unk140; /* 0x140 */
    f32 unk144; /* 0x144 */
    u8 unk148; /* 0x148 */
    u8 hadFieldMonster; /* 0x149 */
    u8 unk14A[0x2];
    f32 unk14C[3]; /* 0x14C */
    f32 unk158; /* 0x158 */
    f32 unk15C; /* 0x15C */
    f32 unk160; /* 0x160 */
    void *racerByRank[8]; /* 0x164 Racer */
    s32 rank; /* 0x184 */
    f32 framesSinceCard; /* 0x188 */
    u8 cardUsed; /* 0x18C */
    u8 unk18D[0xB];
    void *aiCard; /* 0x198 AICardData */
    s32 racerNo; /* 0x19C */
    void *difficultySet; /* 0x1A0 */
    s32 phase; /* 0x1A4 */
    s32 tier; /* 0x1A8 */
    f32 cardCooldown; /* 0x1AC */
} CRaceAICtrlEx; /* size not known, at least 0x1B0 */
s32 Random_Get(void);

/* Puts the computer driver back to the start of a race: no known place on the course, no speed, no steering and
 * fresh timers. */
void CRaceAICtrl_Reset(CRaceAICtrlEx *self) {
    self->autoDrive = 0;
    self->temporary = 0;
    /* -1 = the place on the course has to be searched for. */
    self->segment = -1;
    self->lanePos = 0.5f;
    self->unk28 = 0.0f;
    self->pos.x = self->pos.y = self->pos.z = 0.0f;
    self->prevPos.x = 0.0f;
    self->prevPos.y = 0.0f;
    self->prevPos.z = 0.0f;
    self->moveDir.x = self->moveDir.y = self->moveDir.z = 0.0f;
    self->unkA0.x = 0.0f;
    self->unkA0.y = 0.0f;
    self->unkA0.z = 0.0f;
    self->speed = 0.0f;
    self->prevSpeed = 0.0f;
    self->unk110 = 0.0f;
    self->unk138 = 180.0f;
    /* Random start values between 240 and 600 and between 210 and 360; probably times in frames, so that the racers do not all act alike. */
    self->unk13C = 240.0f + Random_Get() % 361;
    self->unk140 = 210.0f + Random_Get() % 151;
    self->unk144 = 0.0f;
    self->unk148 = 0;
    self->hadFieldMonster = 0;
    self->unk14C[0] = 0.0f;
    self->unk14C[1] = 0.0f;
    self->unk14C[2] = 0.0f;
    self->unk158 = 0.0f;
    self->unk15C = 0.0f;
    self->unk160 = 0.0f;
    self->framesSinceCard = 0.0f;
    self->cardUsed = 0;
    /* -1 = no tuning by difficulty is active. */
    self->phase = -1;
    self->tier = 0;
    self->cardCooldown = 0.0f;
    self->unk48 = 0;
    self->throttle = 0.0f;
    self->steer = 0.0f;
    self->steerPart[0] = self->steerPart[1] = self->steerPart[2] = 0.0f;
    self->unk49 = 0;
    self->unk4A = 0;
}

/* 80055234 size 0x64 proven: second virtual function in the CRaceAICtrl vtable */
void CRaceAICtrl_Update(CRaceAICtrl *self, s32 arg1, s32 arg2, s32 arg3) {
    CRaceAICtrl_UpdateDrive(self, arg1, arg2, arg3);
    CRaceAICtrl_UpdateCards(self, arg1, arg2, arg3);
}
