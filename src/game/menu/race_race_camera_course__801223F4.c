/* game/menu/race_race_camera_course__801223F4.c: CRaceCameraCourse_SetPath. Belongs to game/menu/race_race_camera_course.c, kept apart because its declarations differ from its neighbours'. */
/* 801223F4 size 0x118 likely: start position, target and up vectors | live: ran only where expected */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
typedef struct CourseCamera {
    void *vtable;
    void *stage;
    void *racer;                /* 0x08 */
    VEC3 eye;                   /* 0x0C */
    VEC3 target;                /* 0x18 */
    u8 unk24[0x28];
    VEC3 move;                  /* 0x4C: course direction, without height */
    VEC3 direction;             /* 0x58: move, normalized */
    f32 moveLength;             /* 0x64 */
    f32 progress;               /* 0x68 */
    VEC3 targetFromEye;         /* 0x6C */
} CourseCamera;
VEC3 Vec3_Normalize(VEC3 v);
f32 Vec3_Length(VEC3 v);

/* Puts the course camera at a place. move is its first speed (the height is ignored), target the point it looks
 * at and eye its own place. */
void CRaceCameraCourse_SetPath(CourseCamera *self, VEC3 move, VEC3 target, VEC3 eye) {
    self->move = move;
    self->move.y = 0.0f;
    self->target = target;
    self->eye = eye;
    self->targetFromEye = target - eye;
    self->direction = Vec3_Normalize(self->move);
    self->moveLength = Vec3_Length(self->move);
    self->progress = 0.0f;
}
}
#pragma cplusplus reset
