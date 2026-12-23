/* game/engine/race_race_camera__80031988.c: RaceCamera_Update. Belongs to game/engine/race_race_camera.c, kept apart because its declarations differ from its neighbours'. */
/* 80031988 size 0x178 proven: applies the requested mode, updates the current camera */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
/* CRaceCameraBase: the active camera of a view */
class RaceCameraBase {
public:
    virtual void Reset();  /* 0x08 */
    virtual void Update(); /* 0x0C */
    u8 unk4[0x8];
    VEC3 pos;    /* 0x0C */
    VEC3 target; /* 0x18 */
    VEC3 up;     /* 0x24 */
    f32 fovy;    /* 0x30 */
    f32 twist;   /* 0x34 */
    u8 useTwist; /* 0x38 */
    u8 unk39[0x7];
    f32 coursePos; /* 0x40, used by CRaceCameraBehind */
};
/* RaceCamera: chooses one of the cameras */
struct ViewCamera {
    RaceCameraBase *current;
    RaceCameraBase *behind;
    RaceCameraBase *round;
    RaceCameraBase *replay;
    RaceCameraBase *summon;
    RaceCameraBase *course;
    RaceCameraBase *back;
    s32 mode;          /* 0x1C */
    s32 requestedMode; /* 0x20, -1 none */
    u8 lookBack;       /* 0x24 */
    Racer *target;     /* 0x28 */
    void *ranking;     /* 0x2C */
    VEC3 moveDir;      /* 0x30, direction of the last movement, scaled */
};
f32 Vec3_Length(VEC3 v);
VEC3 Vec3_Normalize(VEC3 v);
void RaceCamera_ApplyMode(ViewCamera *self);
s32 fn_8002BAC4(Racer *racer);

/* Moves the active camera for this frame and works out its movement direction (moveDir). The back camera (mode
 * 6) gets its direction later in RaceCamera_UpdateFinal. */
void RaceCamera_Update(ViewCamera *self) {
    RaceCamera_ApplyMode(self);
    /* This test always returns 1, so the camera always moves. */
    if (fn_8002BAC4(self->target)) {
        VEC3 prevPos = self->current->pos;
        self->current->Update();
        if (self->mode != 6) {
            self->moveDir = self->current->pos - prevPos;
            /* Hardly any movement: use the direction of view with length 0.1. Otherwise turn the movement per frame into movement per second. */
            if (Vec3_Length(self->moveDir) < 0.1f) {
                self->moveDir = Vec3_Normalize(self->current->target - self->current->pos);
                self->moveDir *= 0.1f;
            } else {
                self->moveDir *= 60.0f;
            }
        }
    }
}
}
#pragma cplusplus reset
