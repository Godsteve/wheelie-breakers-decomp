/* game/engine/race_race_camera_part4.c  0x80031F1C-0x80031F6C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

f32 RaceCamera_GetBehindDistance(RaceCamera *self);
f32 RaceCamera_GetBehindHeight(RaceCamera *self);
f32 RaceCamera_GetBehindPitch(RaceCamera *self);
void RaceCamera_RequestMode(RaceCamera *self, s32 arg1);
void RaceCamera_SetBehindDistance(RaceCamera *self, f32 farg0);
void RaceCamera_SetBehindHeight(RaceCamera *self, f32 farg0);
void RaceCamera_SetBehindPitch(RaceCamera *self, f32 farg0);

/* 80031F1C size 0xC tested: live test: Code: CRaceCameraBehind_Update adds this field to y of both the camera pivot and the look-at point. The setter 80031F28 needs the same change. | was RaceCamera_GetBehindUnk78 */
f32 RaceCamera_GetBehindHeight(RaceCamera *self) {
    return M2C_FIELD(self->behind, f32 *, 0x78);
}

/* 80031F28 size 0xC tested: live test: Live: normal value 1.6; +2 raises the camera well above the rider. Rename the getter 80031F1C with it. | was RaceCamera_SetBehindUnk78 */
void RaceCamera_SetBehindHeight(RaceCamera *self, f32 farg0) {
    M2C_FIELD(self->behind, f32 *, 0x78) = farg0;
}

/* 80031F34 size 0xC tested: live test: Code: +7C is the local z offset (0,0,distance) of the camera. The setter 80031F40 needs the same change. | was RaceCamera_GetBehindUnk7C */
f32 RaceCamera_GetBehindDistance(RaceCamera *self) {
    return M2C_FIELD(self->behind, f32 *, 0x7C);
}

/* 80031F40 size 0xC tested: live test: Live: normal value -3.8; three times that puts the camera far behind the rider. The value is negative (an offset along Z), worth a comment. Rename the getter 80031F34 with it. | was RaceCam */
void RaceCamera_SetBehindDistance(RaceCamera *self, f32 farg0) {
    M2C_FIELD(self->behind, f32 *, 0x7C) = farg0;
}

/* 80031F4C size 0xC tested: live test: Code: +84 is used in Mtx34_RotateX(pitch - ...), and the debug menu shows it in degrees. The setter 80031F58 needs the same change. | was RaceCamera_GetBehindUnk84 */
f32 RaceCamera_GetBehindPitch(RaceCamera *self) {
    return M2C_FIELD(self->behind, f32 *, 0x84);
}

/* 80031F58 size 0xC tested: live test: Live: normal value -0.087 rad; +0.6 changes the up/down tilt of the camera. DebugMenu_UpdateMenu converts it between degrees and radians. Rename the getter 80031F4C with it. | was RaceCamer */
void RaceCamera_SetBehindPitch(RaceCamera *self, f32 farg0) {
    M2C_FIELD(self->behind, f32 *, 0x84) = farg0;
}

/* 80031F64 size 0x8 proven: field 20 */
void RaceCamera_RequestMode(RaceCamera *self, s32 arg1) {
    self->requestedMode = arg1;
}
