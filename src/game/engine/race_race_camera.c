/* game/engine/race_race_camera.c  0x80031568-0x80031988. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

void CRaceCameraBack_SetEyeOffset(s32 camera);
void CRaceCameraBack_SetTargetOffset(s32 camera);
void *CRaceCameraBack_ctor(void *arg0);
s32 CRaceCameraBack_dtor(s32 arg0, s32 arg1);
void CRaceCameraBase_SetRacer(void *arg0, s32 arg1);
void CRaceCameraBase_SetStage(void *arg0, s32 arg1);
M2C_UNK CRaceCameraBehind_SetParam(s32);
void *CRaceCameraBehind_ctor(void *arg0);
s32 CRaceCameraBehind_dtor(s32 arg0, s32 arg1);
s32 **CRaceCameraCourse_ctor(s32 **arg0);
s32 CRaceCameraCourse_dtor(s32 arg0, s32 arg1);
void CRaceCameraReplay_Load(void *arg0, s32 arg1);
void CRaceCameraReplay_ResetFrame(void *arg0);
void CRaceCameraReplay_SetBehindCamera(void *arg0, s32 arg1);
void *CRaceCameraReplay_ctor(void *arg0);
void *CRaceCameraReplay_dtor(void *arg0, s32 arg1);
void *CRaceCameraRound_ctor(void *arg0);
s32 CRaceCameraRound_dtor(s32 arg0, s32 arg1);
void CRaceCameraSummon_Load(void *arg0, s32 arg1);
void CRaceCameraSummon_SetFallbackCamera(void *arg0, s32 arg1);
void *CRaceCameraSummon_ctor(void *arg0);
void *CRaceCameraSummon_dtor(void *arg0, s32 arg1);
void RaceCamera_SetBackEyeOffset(RaceCamera *self);
void RaceCamera_SetBackTargetOffset(RaceCamera *self);
void RaceCamera_SetBehindParams(void *arg0);
void RaceCamera_SetResources(RaceCamera *self, s32 arg1);
void RaceCamera_SetStage(RaceCamera *self, s32 arg1);
void RaceCamera_SetTarget(RaceCamera *self, s32 arg1);
RaceCamera *RaceCamera_ctor(RaceCamera *self);
void *RaceCamera_dtor(RaceCamera *self, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 80031568 size 0x104 proven: creates Behind, Round, Replay, Summon, Course and Back cameras (RTTI) */
RaceCamera *RaceCamera_ctor(RaceCamera *self) {
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r3_6;

    var_r3 = operator_new(0xC0, 0);
    if (var_r3 != 0) {
        var_r3 = CRaceCameraBehind_ctor((void *) var_r3);
    }
    self->behind = (void *) var_r3;
    var_r3_2 = operator_new(0x90, 0);
    if (var_r3_2 != 0) {
        var_r3_2 = CRaceCameraRound_ctor((void *) var_r3_2);
    }
    self->round = (void *) var_r3_2;
    var_r3_3 = operator_new(0xA74, 0);
    if (var_r3_3 != 0) {
        var_r3_3 = CRaceCameraReplay_ctor((void *) var_r3_3);
    }
    self->replay = (void *) var_r3_3;
    var_r3_4 = operator_new(0x58, 0);
    if (var_r3_4 != 0) {
        var_r3_4 = CRaceCameraSummon_ctor((void *) var_r3_4);
    }
    self->summon = (void *) var_r3_4;
    var_r3_5 = operator_new(0x78, 0);
    if (var_r3_5 != 0) {
        var_r3_5 = CRaceCameraCourse_ctor((s32 **) var_r3_5);
    }
    self->course = (void *) var_r3_5;
    var_r3_6 = operator_new(0xC0, 0);
    if (var_r3_6 != 0) {
        var_r3_6 = CRaceCameraBack_ctor((void *) var_r3_6);
    }
    self->back = (void *) var_r3_6;
    CRaceCameraReplay_SetBehindCamera(self->replay, (s32) self->behind);
    CRaceCameraSummon_SetFallbackCamera(self->summon, (s32) self->behind);
    self->mode = 0;
    self->current = self->behind;
    self->requestedMode = -1;
    return self;
}

/* 8003166C size 0xF8 proven: deletes them */
void *RaceCamera_dtor(RaceCamera *self, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;

    if (self != NULL) {
        temp_r3 = self->behind;
        if (temp_r3 != NULL) {
            CRaceCameraBehind_dtor((s32) temp_r3, 1);
            self->behind = NULL;
        }
        temp_r3_2 = self->round;
        if (temp_r3_2 != NULL) {
            CRaceCameraRound_dtor((s32) temp_r3_2, 1);
            self->round = NULL;
        }
        temp_r3_3 = self->replay;
        if (temp_r3_3 != NULL) {
            CRaceCameraReplay_dtor(temp_r3_3, 1);
            self->replay = NULL;
        }
        temp_r3_4 = self->summon;
        if (temp_r3_4 != NULL) {
            CRaceCameraSummon_dtor(temp_r3_4, 1);
            self->summon = NULL;
        }
        temp_r3_5 = self->course;
        if (temp_r3_5 != NULL) {
            CRaceCameraCourse_dtor((s32) temp_r3_5, 1);
            self->course = NULL;
        }
        temp_r3_6 = self->back;
        if (temp_r3_6 != NULL) {
            CRaceCameraBack_dtor((s32) temp_r3_6, 1);
            self->back = NULL;
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 80031764 size 0x8 likely: three floats from the bike parameters to CRaceCameraBehind | live: not reached */
void RaceCamera_SetBehindParams(void *arg0) {
    CRaceCameraBehind_SetParam(M2C_FIELD(arg0, s32 *, 4));
}

/* 8003176C size 0x14 tested: live test: It only forwards to CRaceCameraBack_SetEyeOffset. Its partner 80031780 RaceCamera_SetBackOffset2 forwards to SetTargetOffset and should become RaceCamera_SetBackTargetOffset. | was RaceCame */
/* Passes a new eye offset to the back camera, if there is one. A pointer to the offset and the number of the
 * offset set are passed on in registers and are not visible here. */
void RaceCamera_SetBackEyeOffset(RaceCamera *self) {
    void *backCamera;

    backCamera = self->back;
    if (backCamera != NULL) {
        CRaceCameraBack_SetEyeOffset((s32) backCamera);
    }
}

/* 80031780 size 0x14 tested: live test: Forwards to CRaceCameraBack_SetTargetOffset. Live: (0,4,6) makes the back camera look up into the sky. Its pair 8003176C forwards to CRaceCameraBack_SetEyeOffset, so RaceCamera_SetBackEyeOf */
/* Passes a new target offset to the back camera, if there is one. A pointer to the offset and the number of the
 * offset set are passed on in registers and are not visible here. */
void RaceCamera_SetBackTargetOffset(RaceCamera *self) {
    void *backCamera;

    backCamera = self->back;
    if (backCamera != NULL) {
        CRaceCameraBack_SetTargetOffset((s32) backCamera);
    }
}

/* 80031794 size 0x48 likely: forwards resources | live: not reached */
void RaceCamera_SetResources(RaceCamera *self, s32 arg1) {
    CRaceCameraReplay_Load(self->replay, arg1);
    CRaceCameraSummon_Load(self->summon, arg1);
}

/* 800317DC size 0x78 proven: forwards stage to cameras */
void RaceCamera_SetStage(RaceCamera *self, s32 arg1) {
    CRaceCameraBase_SetStage(self->behind, arg1);
    CRaceCameraBase_SetStage(self->round, arg1);
    CRaceCameraBase_SetStage(self->replay, arg1);
    CRaceCameraBase_SetStage(self->summon, arg1);
    CRaceCameraBase_SetStage(self->course, arg1);
    CRaceCameraBase_SetStage(self->back, arg1);
}

/* 80031854 size 0x84 proven: forwards racer to cameras */
void RaceCamera_SetTarget(RaceCamera *self, s32 arg1) {
    CRaceCameraBase_SetRacer(self->behind, arg1);
    CRaceCameraBase_SetRacer(self->round, arg1);
    CRaceCameraBase_SetRacer(self->replay, arg1);
    CRaceCameraReplay_ResetFrame(self->replay);
    CRaceCameraBase_SetRacer(self->summon, arg1);
    CRaceCameraBase_SetRacer(self->course, arg1);
    CRaceCameraBase_SetRacer(self->back, arg1);
    self->target = (Racer *) arg1;
}

/* 800318D8 size 0xB0 proven: first mode */
#pragma cplusplus on
class Obj0 {
public:
    virtual void f08();
};
extern "C" {


/* Resets all six cameras, ends looking back and drops a requested camera change. */
void RaceCamera_Reset(RaceCamera *self) {
    void *behindCam;
    void *roundCam;
    void *replayCam;
    void *summonCam;
    void *courseCam;
    void *backCam;

    behindCam = (void *) (self->behind);
    ((Obj0 *) behindCam)->f08();
    roundCam = (void *) (self->round);
    ((Obj0 *) roundCam)->f08();
    replayCam = (void *) (self->replay);
    ((Obj0 *) replayCam)->f08();
    summonCam = (void *) (self->summon);
    ((Obj0 *) summonCam)->f08();
    courseCam = (void *) (self->course);
    ((Obj0 *) courseCam)->f08();
    backCam = (void *) (self->back);
    ((Obj0 *) backCam)->f08();
    self->lookBack = 0;
    self->requestedMode = -1;
}
}
#pragma cplusplus reset
