/* game/race1/race_stage__8004F1DC.c: ResNode_GetWorldTranslation. Belongs to game/race1/race_stage.c, kept apart because its declarations differ from its neighbours'. */
/* 8004F1DC size 0x318 likely: walks ResNode parents, asserts from g3d_resnode_ac.h | live: ran only where expected */
#include "wb/race1.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/vec_r3a.h"
extern "C" {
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
void Mtx34_ctor(_MTX34 *self);
void Mtx34_dtor(_MTX34 *self, s16 inCharge);
struct GameMtx : _MTX34 {
    GameMtx() { Mtx34_ctor(this); }
    ~GameMtx() { Mtx34_dtor(this, -1); }
};
void Mtx34_SetTrans(GameMtx *mtx, const RaceVec3 *trans);
void Mtx34_RotateXYZ(GameMtx *mtx, const RaceVec3 *rotate);
void Mtx34_Scale(GameMtx *mtx, const RaceVec3 *scale);
GameMtx Mtx34_Concat(const GameMtx *a, const GameMtx *b);
VEC3 Mtx34_GetTrans(const GameMtx *mtx);

/* World position of a node in the bind pose: concatenates the matrices up to the root. */
VEC3 ResNode_GetWorldTranslation(ResNode *node) {
    GameMtx world;
    ResNode parent;

    Mtx34_SetTrans(&world, &ResNode_ref(node)->translate);
    Mtx34_RotateXYZ(&world, &ResNode_ref(node)->rotate);
    Mtx34_Scale(&world, &ResNode_ref(node)->scale);
    parent = ResNode_GetParent(node);
    while (parent != NULL) {
        GameMtx local;

        Mtx34_SetTrans(&local, &ResNode_ref(&parent)->translate);
        Mtx34_RotateXYZ(&local, &ResNode_ref(&parent)->rotate);
        Mtx34_Scale(&local, &ResNode_ref(&parent)->scale);
        world = Mtx34_Concat(&local, &world);
        parent = ResNode_GetParent(&parent);
    }
    return Mtx34_GetTrans(&world);
}
}
#pragma cplusplus reset
