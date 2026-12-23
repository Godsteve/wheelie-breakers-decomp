/* game/race2/graphics_anm_set.c  0x8007BEB8-0x8007C298. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void AnmSet_LoadIndex(AnmSet *self, s32 arg1, void *arg2, s32 arg3, s32 arg4);
void AnmSet_LoadName(AnmSet *self, s32 arg1, void *arg2, s32 arg3, s32 arg4);
void *AnmSet_ctorIndex(AnmSet *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void *AnmSet_ctorName(AnmSet *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void *AnmSet_ctorSharedIndex(void *arg0, s32 arg1);
void *AnmSet_ctorSharedName(void *arg0, s32 arg1);
void *AnmSet_dtor(AnmSet *self, s32 arg1);
void Destroy__Q34nw4r3g3d6G3dObjFv(void *arg0);
s32 G3dResource_IsValid(s32 *arg0);
s32 **G3dResource_ctor(s32 **arg0, s32 arg1);
s32 *G3dResource_dtor(s32 *arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 operator_new(s32 arg0, s32 arg1);

/* 8007BEB8 size 0xA8 proven: creates own G3dRes then loads all anim kinds by index */
void *AnmSet_ctorIndex(AnmSet *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 var_r3;

    self->res = NULL;
    self->anmObj[0] = NULL;
    self->anmObj[1] = NULL;
    self->anmObj[2] = NULL;
    self->anmObj[3] = NULL;
    self->anmObj[4] = NULL;
    self->anmObj[5] = NULL;
    var_r3 = operator_new(4, 0);
    if (var_r3 != 0) {
        var_r3 = G3dResource_ctor((s32 **) var_r3, arg1);
    }
    self->res = (void *) var_r3;
    if (G3dResource_IsValid((s32 *) var_r3) != 0) {
        AnmSet_LoadIndex(self, (s32) self->res, (void *) arg2, arg3, arg4);
    }
    self->ownsRes = 1;
    return self;
}

/* 8007BF60 size 0xA8 proven: creates own G3dRes then loads all anim kinds by name */
void *AnmSet_ctorName(AnmSet *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 var_r3;

    self->res = NULL;
    self->anmObj[0] = NULL;
    self->anmObj[1] = NULL;
    self->anmObj[2] = NULL;
    self->anmObj[3] = NULL;
    self->anmObj[4] = NULL;
    self->anmObj[5] = NULL;
    var_r3 = operator_new(4, 0);
    if (var_r3 != 0) {
        var_r3 = G3dResource_ctor((s32 **) var_r3, arg1);
    }
    self->res = (void *) var_r3;
    if (G3dResource_IsValid((s32 *) var_r3) != 0) {
        AnmSet_LoadName(self, (s32) self->res, (void *) arg2, arg3, arg4);
    }
    self->ownsRes = 1;
    return self;
}

/* 8007C008 size 0x5C proven: uses caller's G3dRes, by index */
#define AnmSet_LoadIndex ((M2C_UNK (*)())AnmSet_LoadIndex)
void *AnmSet_ctorSharedIndex(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    AnmSet_LoadIndex();
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    return arg0;
}
#undef AnmSet_LoadIndex

/* 8007C064 size 0x5C proven: uses caller's G3dRes, by name */
#define AnmSet_LoadName ((M2C_UNK (*)())AnmSet_LoadName)
void *AnmSet_ctorSharedName(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    AnmSet_LoadName();
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    return arg0;
}
#undef AnmSet_LoadName

/* 8007C0C0 size 0xD8 proven: destroys chr/clr/shp/texsrt/texpat/vis AnmObj and own resource */
void *AnmSet_dtor(AnmSet *self, s32 arg1) {
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;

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
        temp_r3_6 = self->anmObj[5];
        if (temp_r3_6 != NULL) {
            Destroy__Q34nw4r3g3d6G3dObjFv(temp_r3_6);
        }
        if (self->ownsRes & 1) {
            temp_r3_7 = self->res;
            if (temp_r3_7 != NULL) {
                G3dResource_dtor((s32 *) temp_r3_7, 1);
                self->res = NULL;
            }
        }
        if (arg1 > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 8007C198 size 0x100 proven: calls AnmObj SetUpdateRate on each kind */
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
void AnmSet_SetRate(AnmSet *self, f32 rate);

/* Sets the play speed of all six animations. The speed is multiplied by the frame rate factor of the set. */
void AnmSet_SetRate(AnmSet *self, f32 rate) {
    f32 updateRate = rate * self->rate;

    if (self->anmObj[0] != NULL) {
        ((AnmObj *) self->anmObj[0])->SetUpdateRate(updateRate);
    }
    if (self->anmObj[1] != NULL) {
        ((AnmObj *) self->anmObj[1])->SetUpdateRate(updateRate);
    }
    if (self->anmObj[2] != NULL) {
        ((AnmObj *) self->anmObj[2])->SetUpdateRate(updateRate);
    }
    if (self->anmObj[3] != NULL) {
        ((AnmObj *) self->anmObj[3])->SetUpdateRate(updateRate);
    }
    if (self->anmObj[4] != NULL) {
        ((AnmObj *) self->anmObj[4])->SetUpdateRate(updateRate);
    }
    if (self->anmObj[5] != NULL) {
        ((AnmObj *) self->anmObj[5])->SetUpdateRate(updateRate);
    }
}
}
