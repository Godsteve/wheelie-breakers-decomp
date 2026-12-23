/* game/engine/race_race_camera_part5.c  0x800320E8-0x80032188. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CRaceCameraReplay_ResetBox(void *arg0);
void CRaceCameraReplay_SetAutoZoom(void *camera, s32 limit);
void RaceCamera_ResetReplayBox(RaceCamera *self);
void RaceCamera_SetBackFovy(RaceCamera *self, f32 farg0);
void RaceCamera_SetFovy(RaceCamera *self, f32 farg0);
void RaceCamera_SetReplayAutoZoom(RaceCamera *self, s32 limit);

/* 800320E8 size 0x64 tested: same float 30 in all six cameras | live: picture zooms with 30, all six cameras */
void RaceCamera_SetFovy(RaceCamera *self, f32 farg0) {
    void *temp_r3;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;

    temp_r4 = self->behind;
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, f32 *, 0x30) = farg0;
    }
    temp_r4_2 = self->round;
    if (temp_r4_2 != NULL) {
        M2C_FIELD(temp_r4_2, f32 *, 0x30) = farg0;
    }
    temp_r4_3 = self->replay;
    if (temp_r4_3 != NULL) {
        M2C_FIELD(temp_r4_3, f32 *, 0x30) = farg0;
    }
    temp_r4_4 = self->summon;
    if (temp_r4_4 != NULL) {
        M2C_FIELD(temp_r4_4, f32 *, 0x30) = farg0;
    }
    temp_r4_5 = self->course;
    if (temp_r4_5 != NULL) {
        M2C_FIELD(temp_r4_5, f32 *, 0x30) = farg0;
    }
    temp_r3 = self->back;
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, f32 *, 0x30) = farg0;
    }
}

/* 8003214C size 0x14 tested: live test: Repeated live in camera mode 6: the back camera's +AC held 30.0, 90 gives a very wide picture, 30 the normal one. RaceManager_SetupViewports sets it right after RaceCamera_SetFovy. | was Ra */
void RaceCamera_SetBackFovy(RaceCamera *self, f32 farg0) {
    void *temp_r3;

    temp_r3 = self->back;
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, f32 *, 0xAC) = farg0;
    }
}

/* 80032160 size 0x14 tested: live test: The old name says nothing, but 'BoxLimit' is wrong too. The byte +A0 is copied to +A1, and that switches the automatic zoom. Live in replay mode: with 0 the fov (+30) stayed at 50 in all 48 */
/* Passes the setting for the automatic zoom on to the replay camera, if there is one. */
void RaceCamera_SetReplayAutoZoom(RaceCamera *self, s32 limit) {
    if (self->replay != NULL) {
        CRaceCameraReplay_SetAutoZoom(self->replay, limit);
    }
}

/* 80032174 size 0x14 tested: live test: Forwards to CRaceCameraReplay_ResetBox. Live: the call set frame to 0 and box to -1; 0.3 s after the camera ran again they were 165 and 8. Its neighbour 80032160 (RaceCamera_ReplayCall3) fo */
void RaceCamera_ResetReplayBox(RaceCamera *self) {
    void *temp_r3;

    temp_r3 = self->replay;
    if (temp_r3 != NULL) {
        CRaceCameraReplay_ResetBox(temp_r3);
    }
}
