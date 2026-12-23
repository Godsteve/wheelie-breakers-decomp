/* game/menu/race_race_camera_replay__80113B24.c: CRaceCameraReplay_UpdateBox. Belongs to game/menu/race_race_camera_replay.c, kept apart because its declarations differ from its neighbours'. */
/* 80113B24 size 0x378 proven: picks box that holds the racer, random camera type */
#include "wb/menu.h"

#pragma dont_inline off
#pragma inline_depth(8)
#pragma always_inline on
#pragma cplusplus on
extern "C" {
/* Mersenne twister, the "mt19937ar-cok" form: a new state is made when all numbers are used up */
typedef struct Random {
    u32 state[624];             /* 0x000 */
    s32 left;                   /* 0x9C0 */
    s32 isInitialized;
    u32 *next;                  /* 0x9C8 */
    s32 callCount;
} Random;

/* base class of all race cameras */
class OwnerCamera {
public:
    virtual void Start();       /* 0x08 */
    virtual void Update();      /* 0x0C */

    void *course;
    void *racer;
    Vec3f eye;                  /* 0x0C */
    Vec3f target;               /* 0x18 */
};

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
    OwnerCamera *ownerCamera;          /* 0x9C */
    u8 unkA0;
    u8 unkA1;
    Random random;              /* 0xA4 */
};

void CRaceCameraReplay_Random(ReplayCamera *self);
s32 CRaceCameraReplay_IsInBox(ReplayCamera *self, s32 box, Vec3f *pos);
void CRaceCameraReplay_UpdateFixed(ReplayCamera *self);
void CRaceCameraReplay_UpdateFollow(ReplayCamera *self);
void CRaceCameraReplay_UpdateRacer(ReplayCamera *self);
void *Racer_GetDuel(void *racer);
s32 RacerDuel_HasFieldMonster(void *duel);

typedef struct ReplayRacer {
    u8 unk0[0x42C];
    Vec3f pos;
} ReplayRacer;

static inline u32 Replay_NextRandom(ReplayCamera *self) {
    if (--self->random.left == 0) {
        CRaceCameraReplay_Random(self);
    }
    u32 value = *self->random.next++;
    value ^= value >> 11;
    value ^= (value << 7) & 0x9D2C5680;
    value ^= (value << 15) & 0xEFC60000;
    value ^= value >> 18;
    self->random.callCount++;
    return value;
}

/* Moves the replay camera that follows a racer. When the time of the current shot is over, picks a new one: a
 * camera box if the racer is inside one, otherwise a random choice of two cameras that move with the bike. Then
 * updates the camera of the chosen type. */
void CRaceCameraReplay_UpdateBox(ReplayCamera *self) {
    /* time for a new shot; unkA0 = automatic zoom on */
    if (self->frame <= 0) {
        self->unkA1 = self->unkA0;
        Vec3f pos = ((ReplayRacer *)self->racer)->pos;
        s32 oldBox = self->boxIndex;

        self->boxIndex = -1;
        for (s32 i = 0; i < self->boxCount; i++) {
            /* first box that contains the racer */
            if (CRaceCameraReplay_IsInBox(self, i, &pos)) {
                self->boxIndex = i;
                break;
            }
        }
        /* types: 0 fixed, 1 moves on a line, 2 beside the bike, 3 normal camera behind the bike */
        if (self->boxIndex >= 0) {
            self->cameraType = self->boxes[self->boxIndex].mode;
        } else if (Replay_NextRandom(self) % 2 == 0) {
            self->cameraType = 2;
        } else {
            self->cameraType = 3;
            self->ownerCamera->Start();
        }
        self->isNewBox = 1;
        /* the shot lasts 150 to 209 frames, about 3 seconds */
        self->frame = Replay_NextRandom(self) % 60 + 150;
        if (self->boxIndex != oldBox) {
            if (self->unkA1) {
                /* unk30 is the view angle: 30 percent of the shots start wide (75 degrees) and zoom in; -1 = take the right value at once */
                if ((s32)(Replay_NextRandom(self) % 100) < 30) {
                    self->unk30 = 75.0f;
                } else {
                    self->unk30 = -1.0f;
                }
            } else {
                self->unk30 = -1.0f;
            }
        }
        /* with a monster on the field the camera looks between it and the racer */
        self->hasMonster = RacerDuel_HasFieldMonster(Racer_GetDuel(self->racer));
        self->unk40 = -1.0f;
    }
    /* move the camera */
    switch (self->cameraType) {
    case 0:
        CRaceCameraReplay_UpdateFixed(self);
        break;
    case 1:
        CRaceCameraReplay_UpdateFollow(self);
        break;
    case 2:
        CRaceCameraReplay_UpdateRacer(self);
        break;
    case 3:
        /* copy place and target of the camera behind the bike */
        self->ownerCamera->Update();
        self->eye.x = self->ownerCamera->eye.x;
        self->eye.y = self->ownerCamera->eye.y;
        self->eye.z = self->ownerCamera->eye.z;
        self->target.x = self->ownerCamera->target.x;
        self->target.y = self->ownerCamera->target.y;
        self->target.z = self->ownerCamera->target.z;
        self->unk30 = 75.0f;
        break;
    }
    self->unk46 = 1;
    self->frame--;
}
}
#pragma cplusplus reset
