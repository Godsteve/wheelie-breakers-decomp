/* game/engine/race_race_camera__80031E10.c: RaceCamera_GetUp. Belongs to game/engine/race_race_camera.c, kept apart because its declarations differ from its neighbours'. */
/* 80031E10 size 0x20 tested: current camera vector 24 | live: equals the up vector of the active camera */
#include "wb/engine.h"

typedef struct CameraBase { u8 unk0[0xC]; Vec3f pos; Vec3f target; Vec3f up; } CameraBase;

/* Returns the up direction of the active camera. */
Vec3f RaceCamera_GetUp(RaceCamera *self) {
    return ((CameraBase *)self->current)->up;
}
