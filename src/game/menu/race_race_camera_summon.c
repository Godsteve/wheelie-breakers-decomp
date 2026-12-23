/* game/menu/race_race_camera_summon.c  0x801207F8-0x80120974. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CRaceCameraBase_ctor(void *arg0);
void CRaceCameraSummon_Init(CRaceCameraSummon *self);
void CRaceCameraSummon_Load(CRaceCameraSummon *self, s32 arg1);
void CRaceCameraSummon_SetFallbackCamera(CRaceCameraSummon *self, s32 arg1);
void CRaceCameraSummon_SetType(CRaceCameraSummon *self, s32 arg1);
void CRaceCameraSummon_Update(CRaceCameraSummon *self);
void CRaceCameraSummon_UpdateAnim(CRaceCameraSummon *self);
CRaceCameraSummon *CRaceCameraSummon_ctor(CRaceCameraSummon *self);
CRaceCameraSummon *CRaceCameraSummon_dtor(CRaceCameraSummon *self, s32 mode);
s32 **G3dResource_ctor(s32 **arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
s32 RaceResource_GetSummonCam(void *arg0);
void __dl__FPv(s32 arg0);
extern void *__vt__CRaceCameraSummon[];
s32 dtor_80071B88(s32 arg0, s32 arg1);
s32 operator_new(s32 arg0, s32 arg1);

/* 801207F8 size 0x48 proven: writes RTTI vtable lbl_8027F888 */
/* Sets up the summon camera without a camera file. */
CRaceCameraSummon *CRaceCameraSummon_ctor(CRaceCameraSummon *self) {
    CRaceCameraBase_ctor(self);
    self->vtable = __vt__CRaceCameraSummon;
    self->res = NULL;
    self->type = 0;
    return self;
}

/* 80120840 size 0x88 proven: restores RTTI vtable, frees Res */
/* Frees the summon camera and its camera file. The object itself is freed only when mode is above 0. */
CRaceCameraSummon *CRaceCameraSummon_dtor(CRaceCameraSummon *self, s32 mode) {
    if (self != NULL) {
        self->vtable = __vt__CRaceCameraSummon;
        if (self->res != NULL) {
            G3dResource_dtor(self->res, 1);
            self->res = NULL;
        }
        dtor_80071B88(self, 0);
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 801208C8 size 0x5C proven: Res from race archive */
void CRaceCameraSummon_Load(CRaceCameraSummon *self, s32 arg1) {
    s32 temp_r31;
    s32 var_r3;

    temp_r31 = RaceResource_GetSummonCam((void *) arg1);
    var_r3 = operator_new(4, 1);
    if (var_r3 != 0) {
        var_r3 = G3dResource_ctor((s32 **) var_r3, temp_r31);
    }
    self->res = (void *) var_r3;
}

/* 80120924 size 0x8 tested: live test: Code: UpdateAnim runs this camera and copies its eye, target and fov when both the L and the R summon camera are blocked by a wall. RaceCamera_ctor passes the behind camera. | was CRaceCame */
void CRaceCameraSummon_SetFallbackCamera(CRaceCameraSummon *self, s32 arg1) {
    self->unk4C = arg1;
}

/* 8012092C size 0xC proven: vtable slot +08 of RTTI class CRaceCameraSummon */
void CRaceCameraSummon_Init(CRaceCameraSummon *self) {
    self->frame = 0;
    CRaceCameraSummon_UpdateAnim(self);
}

/* 80120938 size 0x10 proven: vtable slot +0c of RTTI class CRaceCameraSummon */
void CRaceCameraSummon_Update(CRaceCameraSummon *self) {
    self->frame += 1;
    CRaceCameraSummon_UpdateAnim(self);
}

/* 80120948 size 0x2C proven: +54 clamped to 0..0x1f */
void CRaceCameraSummon_SetType(CRaceCameraSummon *self, s32 arg1) {
    self->type = arg1;
    if (arg1 < 0) {
        self->type = 0;
    }
    if ((s32) self->type >= 0x20) {
        self->type = 0x1F;
    }
}
