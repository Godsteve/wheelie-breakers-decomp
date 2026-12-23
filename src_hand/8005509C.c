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
