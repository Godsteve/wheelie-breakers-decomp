/* game/engine/race_race_camera__80031C88.c: RaceCamera_ApplyToLayers. Belongs to game/engine/race_race_camera.c, kept apart because its declarations differ from its neighbours'. */
/* 80031C88 size 0xA4 proven: writes camera to the scene layers */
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
void CRaceCameraBase_ApplyToScreens(RaceCameraBase *self, void *layer, void *layer2, void *layer3, void *layer4, void *layer5);

/* Passes the view of the active camera on to five scene layers. */
void RaceCamera_ApplyToLayers(ViewCamera *self, void *layer, void *layer2, void *layer3, void *layer4, void *layer5) {
    VEC3 toTarget = self->current->target - self->current->pos;
    Vec3_Length(toTarget); /* the result is not used */
    CRaceCameraBase_ApplyToScreens(self->current, layer, layer2, layer3, layer4, layer5);
}
}
#pragma cplusplus reset
