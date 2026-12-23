/* game/race1/race_stage_part2.c  0x8004F4F4-0x8004F7F0. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"


/* 8004F4F4 size 0x2FC likely: multiplies the local matrices of the parent chain | live: ran only where expected */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
typedef struct Mtx34View { f32 m[3][4]; } Mtx34View;
/* nw4r::g3d::ResNode: one node of a model file; offsets are relative to the node */
typedef struct ResNodeData {
    u8 unk0[0x20];
    RaceVec3 scale;       /* 0x20 */
    RaceVec3 rotate;      /* 0x2C */
    RaceVec3 translate;   /* 0x38 */
    u8 unk44[0x18];
    s32 toParent;         /* 0x5C */
} ResNodeData;
/* the wrapper class only holds the pointer; its methods check it on every use */
typedef ResNodeData *ResNode;

extern const char lbl_80267BF0[]; /* "NW4R:Failed assertion !((u32)p & 0x3)" */
extern const char lbl_80267C18[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80268274[]; /* "%s::%s: Object not valid." */
extern const char lbl_80268290[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B11D8[4]; /* "ref" */
extern const char lbl_803B11DC[4]; /* "ref" */
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
void *Mtx34_ctor(Mtx34View *mtx);
void *Mtx34_dtor(Mtx34View *mtx, s16 del);
void Mtx34_SetTrans(Mtx34View *mtx, const RaceVec3 *trans);
void Mtx34_RotateXYZ(Mtx34View *mtx, const RaceVec3 *rotate);
void Mtx34_Scale(Mtx34View *mtx, const RaceVec3 *scale);
void Mtx34_Concat(Mtx34View *out, const Mtx34View *a, const Mtx34View *b);
void Mtx34_GetTrans(RaceVec3 *out, const Mtx34View *mtx);

static inline ResNodeData *ResNode_ref(ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B11D8);
    }
    return *self;
}

/* the const version in the original: same text, other copies of the strings */
static inline ResNodeData *ResNode_constRef(const ResNode *self) {
    if (*self == NULL) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B11DC);
    }
    return *self;
}

static inline ResNode ResNode_Make(void *data) {
    if (((u32)data & 3) != 0) {
        Panic__Q24nw4r2dbFPCciPCce(lbl_80267C18, 0x2C, lbl_80267BF0);
    }
    return (ResNode)data;
}

static inline ResNode ResNode_GetParent(ResNode *self) {
    ResNodeData *data = ResNode_constRef(self);

    if (data->toParent != 0) {
        return ResNode_Make((u8 *)data + data->toParent);
    }
    return NULL;
}

/* World matrix of a node in the bind pose: concatenates the matrices up to the root. */
void ResNode_CalcWorldMtx(Mtx34View *out, ResNode *node) {
    ResNode parent;

    Mtx34_ctor(out);
    Mtx34_SetTrans(out, &ResNode_ref(node)->translate);
    Mtx34_RotateXYZ(out, &ResNode_ref(node)->rotate);
    Mtx34_Scale(out, &ResNode_ref(node)->scale);
    parent = ResNode_GetParent(node);
    while (parent != NULL) {
        Mtx34View local;
        Mtx34View result;

        Mtx34_ctor(&local);
        Mtx34_SetTrans(&local, &ResNode_ref(&parent)->translate);
        Mtx34_RotateXYZ(&local, &ResNode_ref(&parent)->rotate);
        Mtx34_Scale(&local, &ResNode_ref(&parent)->scale);
        Mtx34_Concat(&result, &local, out);
        *out = result;
        Mtx34_dtor(&result, -1);
        parent = ResNode_GetParent(&parent);
        Mtx34_dtor(&local, -1);
    }
}
#pragma pop
