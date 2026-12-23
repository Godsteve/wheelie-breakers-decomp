/* game/menu/race_race_camera_back__801243CC.c: CRaceCameraBack_Init. Belongs to game/menu/race_race_camera_back.c, kept apart because its declarations differ from its neighbours'. */
/* 801243CC size 0x2B8 proven: vtable slot +08 of RTTI class CRaceCameraBack */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 {
    f32 m[3][4];
    Mtx34() {}
};
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flags);
typedef struct CameraRacer {
    u8 unk0[0xE4];
    s32 bodyNode;               /* 0xE4 */
    u8 unkE8[0x344];
    VEC3 pos;                   /* 0x42C */
} CameraRacer;

typedef struct RacerModel {
    void *res;
    void *scnMdl;               /* 0x04 */
} RacerModel;

typedef struct BackCamera {
    void *vtable;
    void *stage;
    CameraRacer *racer;         /* 0x08 */
    VEC3 eye;                   /* 0x0C */
    VEC3 target;                /* 0x18 */
    u8 unk24[0x24];
    VEC3 eyeOffset[2];          /* 0x48 */
    VEC3 targetOffset[2];       /* 0x60 */
    VEC3 unk78;
    VEC3 unk84;
    VEC3 eyeFromRacer;          /* 0x90 */
    VEC3 targetFromRacer;       /* 0x9C */
    u8 reset;                   /* 0xA8 */
    u8 unkA9[0x13];
    s32 offsetIndex;            /* 0xBC */
} BackCamera;

Mtx34 Racer_GetMatrix3CC(CameraRacer *racer);
RacerModel *Racer_GetModel(CameraRacer *racer, s32 index);
s32 GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(void *self, Mtx34 *out, s32 type, u32 node);
VEC3 Mtx34_GetTrans(const Mtx34 *self);
void Mtx34_SetTransColumn(Mtx34 *self, const VEC3 &trans);
void Mtx34_Scale(Mtx34 *self, const VEC3 &scale);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *in);

static inline VEC3 CameraRacer_GetPos(const CameraRacer *racer) {
    return racer->pos;
}

/* Places the back camera (mode 6). The eye and the target are measured from one node of the rider model, and
 * their distance from the racer is kept for the following frames. */
void CRaceCameraBack_Init(BackCamera *self) {
    self->reset = 1;
    self->unk78 = VEC3(0.0f, 0.0f, 0.0f);
    self->unk84 = VEC3(0.0f, 0.0f, 0.0f);
    self->eye = CameraRacer_GetPos(self->racer);
    /* start values that stay when there is no racer */
    self->eyeFromRacer = VEC3(0.0f, 0.0f, 0.0f);
    self->targetFromRacer = VEC3(0.0f, 0.0f, 1.0f);
    if (self->racer != NULL) {
        Mtx34 bodyMtx;

        Mtx34_ctor(&bodyMtx);
        Mtx34 mtx = Racer_GetMatrix3CC(self->racer);
        RacerModel *model = Racer_GetModel(self->racer, 0);
        /* position of the node; if the model cannot give it, use the matrix of the racer */
        if (!GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(
                model->scnMdl, &bodyMtx, 1, self->racer->bodyNode)) {
            bodyMtx = mtx;
        }
        /* rotation of the racer, position of the node */
        Mtx34_SetTransColumn(&mtx, Mtx34_GetTrans(&bodyMtx));
        Mtx34_Scale(&mtx, VEC3(10.0f, 10.0f, 10.0f));
        self->eye = Mtx34_MultVec(&mtx, &self->eyeOffset[self->offsetIndex]);
        self->target = Mtx34_MultVec(&mtx, &self->targetOffset[self->offsetIndex]);
        VEC3 pos = self->racer->pos;
        /* keep the distances */
        self->eyeFromRacer = self->eye - pos;
        self->targetFromRacer = self->target - pos;
        Mtx34_dtor(&mtx, -1);
        Mtx34_dtor(&bodyMtx, -1);
    }
}
}
#pragma cplusplus reset
