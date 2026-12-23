/* game/engine/race_race_camera__80031D4C.c: RaceCamera_GetDirection. Belongs to game/engine/race_race_camera.c, kept apart because its declarations differ from its neighbours'. */
/* 80031D4C size 0xC4 proven: normalised target - position */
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
VEC3 Vec3_Normalize(VEC3 v);

/* viewing direction of the active camera, (0, 0, 1) if it looks at its own position */
VEC3 RaceCamera_GetDirection(ViewCamera *self) {
    VEC3 dir = self->current->target - self->current->pos;
    if (dir.LenSq() < 0.0001f) {
        dir.x = dir.y = 0.0f;
        dir.z = 1.0f;
    } else {
        dir = Vec3_Normalize(dir);
    }
    return dir;
}
}
#pragma cplusplus reset
