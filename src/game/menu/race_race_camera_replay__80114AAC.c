/* game/menu/race_race_camera_replay__80114AAC.c: CRaceCameraReplay_Random. Belongs to game/menu/race_race_camera_replay.c, kept apart because its declarations differ from its neighbours'. */
/* 80114AAC size 0x324 proven: MT19937 step: 0x6c078965, seed 0x1571, state at +a4 */
#include "wb/menu.h"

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
#define MT_M 397
#define MIX_BITS(u, v) (((u) & 0x80000000) | ((v) & 0x7FFFFFFF))
#define TWIST(u, v) ((MIX_BITS(u, v) >> 1) ^ ((v) & 1 ? 0x9908B0DF : 0))

/* Makes the next 624 random numbers for the replay camera (Mersenne Twister). Sets the generator up first if
 * that has not happened, with the usual start value 5489. */
void CRaceCameraReplay_Random(ReplayCamera *self) {
    s32 j;
    u32 *p = self->random.state;

    /* first use: fill the table */
    if (self->random.isInitialized == 0) {
        self->random.state[0] = 5489;
        for (j = 1; j < MT_N; j++) {
            self->random.state[j] = 1812433253 * (self->random.state[j - 1] ^ (self->random.state[j - 1] >> 30)) + j;
        }
        self->random.left = 1;
        self->random.isInitialized = 1;
        self->random.callCount = 0;
        self->random.next = NULL;
    }
    /* the whole table can be read again from the start */
    self->random.left = MT_N;
    self->random.next = self->random.state;
    /* mix each number with a later one; the second loop and the last line wrap around the table */
    for (j = MT_N - MT_M + 1; --j; p++) {
        *p = p[MT_M] ^ TWIST(p[0], p[1]);
    }
    for (j = MT_M; --j; p++) {
        *p = p[MT_M - MT_N] ^ TWIST(p[0], p[1]);
    }
    *p = p[MT_M - MT_N] ^ TWIST(p[0], self->random.state[0]);
}
