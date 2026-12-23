/* game/engine/race_race_camera_part2.c  0x80031D2C-0x80031D4C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"


/* 80031D2C size 0x20 proven: current camera position */
typedef struct CameraBase { u8 unk0[0xC]; Vec3f pos; Vec3f target; Vec3f up; } CameraBase;

/* Returns the position of the active camera. */
Vec3f RaceCamera_GetPos(RaceCamera *self) {
    return ((CameraBase *)self->current)->pos;
}
