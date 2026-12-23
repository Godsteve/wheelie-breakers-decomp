/* game/race2/graphics_anm.c  0x8007D170-0x8007D4FC. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 Anm_GetObj(Anm *self);
M2C_UNK Anm_LoadIndex(void *, s32, s32, s32);
void Anm_LoadName(Anm *self, void *model, const char *kind, s32 name);
void *Anm_ctorIndex(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void *Anm_ctorName(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
Anm *Anm_ctorOwnName(Anm *self, s32 resData, void *model, s32 kind, s32 name, s32 attach);
void *Anm_dtor(Anm *self, s32 arg1);
void Destroy__Q34nw4r3g3d6G3dObjFv(void *arg0);
s32 G3dResource_IsValid(s32);
s32 **G3dResource_ctor(s32 **arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 8007D170 size 0xA4 proven: creates own G3dRes, one anim kind by name */
#define G3dResource_IsValid ((s32 (*)(s32 *arg0))G3dResource_IsValid)
/* Constructor of an animation that opens its own resource from resData and looks the animation up by name. The
 * resource is deleted together with the animation. kind: 0 joints, 1 visibility, 2 colours, 3 texture patterns,
 * 4 texture movement. */
Anm *Anm_ctorOwnName(Anm *self, s32 resData, void *model, s32 kind, s32 name, s32 attach) {
    self->res = NULL;
    self->anmObj[0] = NULL;
    self->anmObj[1] = NULL;
    self->anmObj[2] = NULL;
    self->anmObj[3] = NULL;
    self->anmObj[4] = NULL;
    self->kind = kind;
    {
        /* 4 is the size of the resource object. */
        void *res = (void *) operator_new(4, 0);
        if (res != NULL) {
            res = (void *) G3dResource_ctor(res, resData);
        }
        self->res = res;
        if (G3dResource_IsValid(res) != 0) {
            Anm_LoadName(self, model, name, attach);
        }
    }
    /* Remember that the resource belongs to this object. */
    self->ownsRes = 1;
    return self;
}
#undef G3dResource_IsValid

/* 8007D214 size 0x94 proven: one anim kind by index */
void *Anm_ctorIndex(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = arg3;
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    if (G3dResource_IsValid(arg1) != 0) {
        Anm_LoadIndex(arg0, arg2, arg4, arg5);
    }
    return arg0;
}

/* 8007D2A8 size 0x94 proven: one anim kind by name */
#define Anm_LoadName ((M2C_UNK (*)(void *, s32, s32, s32))Anm_LoadName)
void *Anm_ctorName(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = arg3;
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    if (G3dResource_IsValid(arg1) != 0) {
        Anm_LoadName(arg0, arg2, arg4, arg5);
    }
    return arg0;
}
#undef Anm_LoadName

/* 8007D33C size 0xC8 proven: destroys the AnmObj of its kind and own resource */
void *Anm_dtor(Anm *self, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;

    if (self != NULL) {
        temp_r3 = self->anmObj[0];
        if (temp_r3 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3);
        }
        temp_r3_2 = self->anmObj[1];
        if (temp_r3_2 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3_2);
        }
        temp_r3_3 = self->anmObj[2];
        if (temp_r3_3 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3_3);
        }
        temp_r3_4 = self->anmObj[3];
        if (temp_r3_4 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3_4);
        }
        temp_r3_5 = self->anmObj[4];
        if (temp_r3_5 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3_5);
        }
        if (self->ownsRes & 1) {
            temp_r3_6 = self->res;
            if (temp_r3_6 != NULL) {
                G3dResource_dtor((s32 *) temp_r3_6, 1);
                self->res = NULL;
            }
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 8007D404 size 0x60 proven: returns AnmObj by kind +1C */
s32 Anm_GetObj(Anm *self) {
    s32 temp_r0;
    void *var_r4;

    temp_r0 = self->kind;
    var_r4 = NULL;
    switch (temp_r0) {                              /* irregular */
    case 0:
        var_r4 = self->anmObj[0];
        break;
    case 1:
        var_r4 = self->anmObj[1];
        break;
    case 2:
        var_r4 = self->anmObj[2];
        break;
    case 3:
        var_r4 = self->anmObj[3];
        break;
    case 4:
        var_r4 = self->anmObj[4];
        break;
    }
    return (s32) var_r4;
}

/* 8007D464 size 0x98 proven: AnmObj vtable+24 */
#pragma cplusplus on
extern "C" {
/* nw4r::g3d::AnmObj, only the slots used by the game */
class AnmObj {
public:
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void SetFrame(f32 frame); /* +1C */
    virtual f32 GetFrame(); /* +20 */
    virtual void UpdateFrame(); /* +24 */
    virtual void SetUpdateRate(f32 rate); /* +28 */
    virtual f32 GetUpdateRate(); /* +2C */
    virtual void Bind(void *resMdl); /* +30 */
    virtual void Release(); /* +34 */
    virtual void v38();
    virtual void Attach(s32 index, void *anmObj); /* +3C */
    virtual void v40();
    virtual void DetachAll(); /* +44 */
    virtual void SetWeight(s32 index, f32 weight); /* +48 */
};
void Anm_UpdateFrame(Anm *self);

/* Moves the animation on by one step. */
void Anm_UpdateFrame(Anm *self) {
    switch (self->kind) {
    case 0:
        ((AnmObj *) self->anmObj[0])->UpdateFrame();
        break;
    case 1:
        ((AnmObj *) self->anmObj[1])->UpdateFrame();
        break;
    case 2:
        ((AnmObj *) self->anmObj[2])->UpdateFrame();
        break;
    case 3:
        ((AnmObj *) self->anmObj[3])->UpdateFrame();
        break;
    case 4:
        ((AnmObj *) self->anmObj[4])->UpdateFrame();
        break;
    }
}
}
