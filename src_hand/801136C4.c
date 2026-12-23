/* Mersenne twister, the "mt19937ar-cok" form: a new state is made when all numbers are used up */
typedef struct Random {
    u32 state[624];             /* 0x000 */
    s32 left;                   /* 0x9C0 */
    s32 isInitialized;
    u32 *next;                  /* 0x9C8 */
    s32 callCount;
} Random;

typedef struct ReplayCamera ReplayCamera;

typedef struct ReplayBox {
    u8 unk0[0x48];
    s32 mode;                   /* 0x48 */
} ReplayBox;

struct ReplayCamera {
    void *vtable;
    void *course;
    void *racer;                /* 0x08 */
    Vec3f eye;                  /* 0x0C */
    Vec3f target;               /* 0x18 */
    u8 unk24[0xC];
    f32 unk30;                  /* 0x30 */
    u8 unk34[0xC];
    f32 unk40;                  /* 0x40 */
    u8 unk44[2];
    u8 unk46;
    u8 unk47[0x31];
    s32 mode;                   /* 0x78 0 animation, other box cameras */
    s32 cameraType;             /* 0x7C 0 fixed, 1 follow, 2 racer, 3 other camera */
    s32 frame;                  /* 0x80 */
    s32 boxIndex;               /* 0x84 */
    u8 isNewBox;                /* 0x88 */
    u8 hasMonster;
    s32 boxCount;               /* 0x8C */
    ReplayBox *boxes;           /* 0x90 */
    u8 unk94[8];
    void *ownerCamera;          /* 0x9C */
    u8 unkA0;
    u8 unkA1;
    Random random;              /* 0xA4 */
};

#define MT_N 624

/* Puts the replay camera in its start state (mode 1, no box, automatic zoom on) and sets up its random number
 * generator. */
void CRaceCameraReplay_Init(ReplayCamera *self) {
    s32 j;

    self->mode = 1;
    self->frame = 0;
    self->boxIndex = -1;
    self->cameraType = -1;
    self->unk46 = 1;
    self->unkA1 = 1;
    self->unkA0 = 1;
    /* Mersenne Twister with start value 0; the big number is part of the standard method */
    self->random.state[0] = 0;
    for (j = 1; j < MT_N; j++) {
        self->random.state[j] = 1812433253 * (self->random.state[j - 1] ^ (self->random.state[j - 1] >> 30)) + j;
    }
    self->random.left = 1;
    self->random.isInitialized = 1;
    self->random.callCount = 0;
    self->random.next = NULL;
}
