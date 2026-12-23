/* game/engine/race_race_camera__80031B00.c: RaceCamera_UpdateFinal. Belongs to game/engine/race_race_camera.c, kept apart because its declarations differ from its neighbours'. */
/* 80031B00 size 0x188 likely: final position and up vector | live: ran only where expected */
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
void CRaceCameraBack_UpdateFollow(RaceCameraBase *self);
extern CLwGraphics *g_graphics;

/* Second camera step of the frame, used only by the back camera (mode 6): it follows the target and gets its
 * movement direction. */
void RaceCamera_UpdateFinal(ViewCamera *self) {
    switch (self->mode) {
    case 6: {
        VEC3 prevPos = self->current->pos;
        CRaceCameraBack_UpdateFollow(self->back);
        self->moveDir = self->current->pos - prevPos;
        /* Hardly any movement: use the direction of view with length 0.1. */
        if (Vec3_Length(self->moveDir) < 0.1f) {
            self->moveDir = Vec3_Normalize(self->current->target - self->current->pos);
            self->moveDir *= 0.1f;
        } else {
            /* Movement per frame times frames per second gives movement per second. */
            f32 frameRate = 60.0f;
            if (g_graphics->thirdRate) {
                frameRate = 20.0f;
            } else if (g_graphics->halfRate) {
                frameRate = 30.0f;
            }
            self->moveDir *= frameRate;
        }
        break;
    }
    }
}
}
#pragma cplusplus reset
