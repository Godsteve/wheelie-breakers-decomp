/* game/menu/race_race_camera_back__80124684.c: CRaceCameraBack_Update. Belongs to game/menu/race_race_camera_back.c, kept apart because its declarations differ from its neighbours'. */
/* 80124684 size 0x94 proven: vtable slot +0c of RTTI class CRaceCameraBack */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct CameraRacer {
    u8 unk0[0x42C];
    VEC3 pos;                   /* 0x42C */
} CameraRacer;

typedef struct BackCamera {
    void *vtable;
    void *stage;
    CameraRacer *racer;         /* 0x08 */
    VEC3 eye;                   /* 0x0C */
    VEC3 target;                /* 0x18 */
    u8 unk24[0x6C];
    VEC3 eyeFromRacer;          /* 0x90 */
    VEC3 targetFromRacer;       /* 0x9C */
} BackCamera;

/* Moves the camera with the racer. The distances stay fixed, so the camera does not turn with the racer. */
void CRaceCameraBack_Update(BackCamera *self) {
    VEC3 pos = self->racer->pos;

    self->eye = pos + self->eyeFromRacer;
    self->target = pos + self->targetFromRacer;
}
}
#pragma cplusplus reset
