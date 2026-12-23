/* game/menu/race_race_camera_replay_part2.c  0x801136B8-0x80113968. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CRaceCameraReplay_ResetBox(CRaceCameraReplay *self);
void CRaceCameraReplay_ResetFrame(CRaceCameraReplay *self);
void CRaceCameraReplay_SetAutoZoom(CRaceCameraReplay *self, s8 arg1);
void CRaceCameraReplay_SetBehindCamera(CRaceCameraReplay *self, s32 arg1);
void CRaceCameraReplay_SetMode(CRaceCameraReplay *self, s32 arg1);
void CRaceCameraReplay_Update(CRaceCameraReplay *self);
void CRaceCameraReplay_UpdateAnim(CRaceCameraReplay *self);
void CRaceCameraReplay_UpdateBox(CRaceCameraReplay *self);
void CReplayCameraBox_ctor(void);

/* 801136B8 size 0x4 proven: element ctor of the array, empty */
void CReplayCameraBox_ctor(void) {

}

/* 801136BC size 0x8 tested: live test: RaceCamera_ctor passes self->behind. Live: +9C of the replay camera is the CRaceCameraBehind object. Camera type 3 copies its position and target. | was CRaceCameraReplay_SetOwnerCamera */
void CRaceCameraReplay_SetBehindCamera(CRaceCameraReplay *self, s32 arg1) {
    self->unk9C = (void *) arg1;
}

/* 801136C4 size 0x250 proven: vtable slot +08 of RTTI class CRaceCameraReplay */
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

/* 80113914 size 0x14 proven: vtable slot +0c of RTTI class CRaceCameraReplay */
void CRaceCameraReplay_Update(CRaceCameraReplay *self) {
    if ((s32) self->mode == 0) {
        CRaceCameraReplay_UpdateAnim(self);
        return;
    }
    CRaceCameraReplay_UpdateBox(self);
}

/* 80113928 size 0x18 tested: +78, resets timer when 0 | live: 0: the intro flight over the course is shown and +80 is 0; 1: the box cameras at the racer */
void CRaceCameraReplay_SetMode(CRaceCameraReplay *self, s32 arg1) {
    self->mode = arg1;
    if (arg1 == 0) {
        self->unk24_[0x22] = 0;
    }
}

/* 80113940 size 0xC tested: live test: Code: it sets frame (+80) to 0. Live, the value went from 78 to 0. It is distinct from ResetBox, which also clears the box. | was CRaceCameraReplay_SetUnk80 */
void CRaceCameraReplay_ResetFrame(CRaceCameraReplay *self) {
    self->frame = 0;
}

/* 8011394C size 0x8 tested: live test: By code: with 0 the field of view is fixed at 50; with 1 it is worked out from the distance (atan of 12/distance) and changes by at most 1 degree per frame. Box tests do not use it. A new v */
void CRaceCameraReplay_SetAutoZoom(CRaceCameraReplay *self, s8 arg1) {
    self->unkA0 = (u8) arg1;
}

/* 80113954 size 0x14 proven: current box = -1 */
void CRaceCameraReplay_ResetBox(CRaceCameraReplay *self) {
    self->frame = 0;
    self->boxIndex = -1;
}
