/* game/engine/race_racer__8002F0E4.c: Racer_UpdateWheelNodes. Belongs to game/engine/race_racer.c, kept apart because its declarations differ from its neighbours'. */
/* 8002F0E4 size 0x5CC proven: wheel, fork and handle nodes */
#include "wb/engine.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_VEC3_REVERSED
#include "wb/vec_r3b.h"
extern "C" {
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1198[8]; /* "ref" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *fmt, ...);
f64 asin(f64 x);

/* nw4r::g3d::ResNodeData, the fields used here */
struct ResNodeData {
    u8 unk0[0x20];
    VEC3 scale;  /* 0x20 */
    VEC3 rotate; /* 0x2C */
};
/* nw4r::g3d::ResNode */
struct ResNode {
    ResNodeData *data;
};
void SetRotate__Q34nw4r3g3d7ResNodeFfff(ResNode *self, f32 x, f32 y, f32 z);
void SetTranslate__Q34nw4r3g3d7ResNodeFfff(ResNode *self, f32 x, f32 y, f32 z);
s32 Model_GetResNode(void *model, s32 id, ResNode *out);

struct BikeWheel {
    u8 unk0[0x40];
    f32 angle; /* 0x40, radians */
};
f32 BikeWheel_GetClampedStroke(BikeWheel *self);

struct BikeParam {
    u8 unk0[0x38];
    s16 wheelType; /* 0x38 */
};

/* the part of Racer used for the wheel nodes; the first index is the model, the second the wheel */
struct WheelRacer {
    u8 unk0[0x40];
    void *models[2]; /* 0x40 */
    u8 unk48[0xA0];
    s32 wheelNodeIds[2][3]; /* 0x0E8 */
    s32 armNodeIds[2][3];   /* 0x100 */
    f32 armLengths[2][3];   /* 0x118 */
    f32 armAngles[2][3];    /* 0x130 */
    VEC3 forkPositions[2];  /* 0x148 */
    VEC3 forkDirections[2]; /* 0x160 */
    u8 unk178[0x354];
    BikeParam *bikeParam; /* 0x4CC */
    u8 unk4D0[0x8];
    BikeWheel *wheels[2]; /* 0x4D8 */
};

static inline ResNodeData &ResNode_Ref(ResNode *self) {
    if (self->data == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1198);
    }
    return *self->data;
}

/* turns the wheel nodes and moves the forks and swing arms of both bike models */
void Racer_UpdateWheelNodes(WheelRacer *self) {
    if (self->bikeParam->wheelType == 0) {
        for (s32 i = 0; i < 2; i++) {
            for (s32 j = 0; j < 2; j++) {
                ResNode node = {NULL};
                if (Model_GetResNode(self->models[i], self->wheelNodeIds[i][j], &node)) {
                    SetRotate__Q34nw4r3g3d7ResNodeFfff(&node, 180.0f * self->wheels[j]->angle / 3.1415927f, 0.0f, 0.0f);
                }
            }
            for (s32 j = 0; j < 2; j++) {
                ResNode node = {NULL};
                if (Model_GetResNode(self->models[i], self->armNodeIds[i][j], &node)) {
                    f32 ratio = BikeWheel_GetClampedStroke(self->wheels[j]) / self->armLengths[i][j];
                    f32 angle;
                    if (ratio < 1.0f && ratio > -1.0f) {
                        angle = 180.0f * (f32)asin(ratio) / 3.1415927f;
                    } else {
                        angle = self->armAngles[i][j];
                    }
                    if (j == 0) {
                        angle *= -1.0f;
                    }
                    SetRotate__Q34nw4r3g3d7ResNodeFfff(&node, angle, 0.0f, 0.0f);
                    self->armAngles[i][j] = angle;
                }
            }
        }
    } else if (self->bikeParam->wheelType == 3) {
        for (s32 i = 0; i < 2; i++) {
            for (s32 j = 0; j < 2; j++) {
                ResNode node = {NULL};
                if (Model_GetResNode(self->models[i], self->wheelNodeIds[i][j], &node)) {
                    f32 angle = 180.0f * self->wheels[j]->angle / 3.1415927f;
                    VEC3 rotate = ResNode_Ref(&node).rotate;
                    SetRotate__Q34nw4r3g3d7ResNodeFfff(&node, angle, 0.0f, rotate.z);
                }
            }
            ResNode fork = {NULL};
            if (Model_GetResNode(self->models[i], self->armNodeIds[i][0], &fork)) {
                f32 stroke = BikeWheel_GetClampedStroke(self->wheels[0]);
                VEC3 pos = self->forkPositions[i] + self->forkDirections[i] * stroke;
                SetTranslate__Q34nw4r3g3d7ResNodeFfff(&fork, pos.x, pos.y, pos.z);
            }
            ResNode arm = {NULL};
            if (Model_GetResNode(self->models[i], self->armNodeIds[i][1], &arm)) {
                f32 ratio = BikeWheel_GetClampedStroke(self->wheels[1]) / self->armLengths[i][1];
                f32 angle;
                if (ratio < 1.0f && ratio > -1.0f) {
                    angle = 180.0f * (f32)asin(ratio) / 3.1415927f;
                } else {
                    angle = self->armAngles[i][1];
                }
                SetRotate__Q34nw4r3g3d7ResNodeFfff(&arm, angle, 0.0f, 0.0f);
                self->armAngles[i][1] = angle;
            }
        }
    } else if (self->bikeParam->wheelType == 1) {
        for (s32 i = 0; i < 2; i++) {
            ResNode node = {NULL};
            if (Model_GetResNode(self->models[i], self->wheelNodeIds[i][1], &node)) {
                SetRotate__Q34nw4r3g3d7ResNodeFfff(&node, 180.0f * self->wheels[1]->angle / 3.1415927f, 0.0f, 0.0f);
            }
        }
    } else {
        for (s32 i = 0; i < 2; i++) {
            for (s32 j = 0; j < 2; j++) {
                ResNode node = {NULL};
                if (Model_GetResNode(self->models[i], self->wheelNodeIds[i][j], &node)) {
                    f32 angle = 180.0f * self->wheels[j]->angle / 3.1415927f;
                    VEC3 rotate = ResNode_Ref(&node).rotate;
                    SetRotate__Q34nw4r3g3d7ResNodeFfff(&node, angle, 0.0f, rotate.z);
                }
            }
            ResNode fork = {NULL};
            if (Model_GetResNode(self->models[i], self->armNodeIds[i][0], &fork)) {
                f32 stroke = BikeWheel_GetClampedStroke(self->wheels[0]);
                VEC3 pos = self->forkPositions[i] + self->forkDirections[i] * stroke;
                SetTranslate__Q34nw4r3g3d7ResNodeFfff(&fork, pos.x, pos.y, pos.z);
            }
            ResNode arm = {NULL};
            if (Model_GetResNode(self->models[i], self->armNodeIds[i][1], &arm)) {
                f32 ratio = BikeWheel_GetClampedStroke(self->wheels[1]) / self->armLengths[i][1];
                f32 angle;
                if (ratio < 1.0f && ratio > -1.0f) {
                    angle = 180.0f * (f32)asin(ratio) / 3.1415927f;
                } else {
                    angle = self->armAngles[i][1];
                }
                SetRotate__Q34nw4r3g3d7ResNodeFfff(&arm, angle, 0.0f, 0.0f);
                self->armAngles[i][1] = angle;
            }
        }
    }
}
}
#pragma cplusplus reset
