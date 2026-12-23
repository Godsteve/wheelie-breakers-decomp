/* game/engine/race_race_camera__80031F6C.c: RaceCamera_ApplyMode. Belongs to game/engine/race_race_camera.c, kept apart because its declarations differ from its neighbours'. */
/* 80031F6C size 0x17C proven: jumptable of seven modes */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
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
f32 RaceRanking_GetCoursePosition(void *self, s32 racerNo);
void CRaceCameraReplay_SetMode(RaceCameraBase *self, s32 mode);
void CRaceCameraCourse_SetPath(RaceCameraBase *self, VEC3 dir, VEC3 target, VEC3 pos);

/* switches to the requested camera */
void RaceCamera_ApplyMode(ViewCamera *self) {
    if (self->requestedMode >= 0) {
        self->mode = self->requestedMode;
        self->requestedMode = -1;
        switch (self->mode) {
        case 0:
            self->current = self->behind;
            self->current->Reset();
            self->current->coursePos = RaceRanking_GetCoursePosition(self->ranking, self->target->index);
            break;
        case 1:
            self->current = self->round;
            break;
        case 2:
            self->current = self->replay;
            CRaceCameraReplay_SetMode(self->current, 1);
            self->lookBack = 0;
            break;
        case 3:
            self->current = self->summon;
            self->lookBack = 0;
            break;
        case 4:
            CRaceCameraCourse_SetPath(self->course, self->moveDir, self->current->target, self->current->pos);
            self->current = self->course;
            break;
        case 5:
            self->current = self->replay;
            CRaceCameraReplay_SetMode(self->current, 0);
            break;
        case 6:
            self->current = self->back;
            self->current->Reset();
            break;
        }
    }
}
}
#pragma cplusplus reset
