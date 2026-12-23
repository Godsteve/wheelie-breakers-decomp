/* game/menu/race_race_camera_replay__801130EC.c: CRaceCameraReplay_Load. Belongs to game/menu/race_race_camera_replay.c, kept apart because its declarations differ from its neighbours'. */
/* 801130EC size 0x5CC proven: course model nodes cambox* to camera box array (0x4c each) */
#include "wb/menu.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma pool_strings on
#define WB_VEC3_REVERSED
#include "wb/nw4r_vec3.h"
extern "C" {
struct Mtx34 {
    f32 m[3][4];
    Mtx34() {}
};
void Mtx34_ctor(Mtx34 *self);
void Mtx34_dtor(Mtx34 *self, s32 flags);
void Panic__Q24nw4r2dbFPCciPCce(const char *file, int line, const char *format, ...);
extern const char lbl_80267BF0[]; /* "NW4R:Failed assertion !((u32)p & 0x3)" */
extern const char lbl_80267C18[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80267C2C[]; /* "%s::%s: Object not valid." */
extern const char lbl_80267C48[]; /* "g3d_resnode_ac.h" */
extern const char lbl_80268274[]; /* "%s::%s: Object not valid." */
extern const char lbl_80268290[]; /* "g3d_resnode_ac.h" */
extern const char lbl_803B11B0[8]; /* "ResNode" */
extern const char lbl_803B1750[4]; /* "ref" */
extern const char lbl_803B1754[4]; /* "ref" */
}

/* nw4r::g3d::ResNodeData */
struct ResNodeData {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 toModel;
    /* 0x08 */ s32 toName;      /* offsets are relative to the node */
    /* 0x0C */ u8 unkC[0x14];
    /* 0x20 */ VEC3 scale;
    /* 0x2C */ VEC3 rotate;
    /* 0x38 */ VEC3 translate;
    /* 0x44 */ VEC3 volumeMin;
    /* 0x50 */ VEC3 volumeMax;
    /* 0x5C */ s32 toParent;
    /* 0x60 */ s32 toChild;
    /* 0x64 */ s32 toNext;
};

/* nw4r::g3d::ResNode, with the assertions of the library build the game used */
struct ResNode {
    ResNodeData *data;

    ResNode(void *p) : data((ResNodeData *)p) {
        if (((u32)p & 3) != 0) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80267C18, 0x2C, lbl_80267BF0);
        }
    }

    bool IsValid() const {
        return data != NULL;
    }

    ResNodeData &ref() {
        if (!IsValid()) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80267C48, 0x2C, lbl_80267C2C, lbl_803B11B0, lbl_803B1750);
        }
        return *data;
    }

    const ResNodeData &ref() const {
        if (!IsValid()) {
            Panic__Q24nw4r2dbFPCciPCce(lbl_80268290, 0x2C, lbl_80268274, lbl_803B11B0, lbl_803B1754);
        }
        return *data;
    }

    ResNode ofs(s32 offset) const {
        if (offset != 0) {
            return ResNode((u8 *)data + offset);
        }
        return ResNode(NULL);
    }

    const char *GetName() {
        ResNodeData &r = ref();

        return r.toName != 0 ? (const char *)&r + r.toName : NULL;
    }

    ResNode GetChildNode() const {
        return ofs(ref().toChild);
    }

    ResNode GetNextSibling() const {
        return ofs(ref().toNext);
    }
};

extern "C" {
/* camera of one part of the course, active while the racer is inside the box */
typedef struct ReplayBox {
    VEC3 pos;
    VEC3 min;                   /* 0x0C, in the space of the box */
    VEC3 max;                   /* 0x18 */
    VEC3 rot;                   /* 0x24 */
    VEC3 cameraPos[2];          /* 0x30: the camera moves from the first to the second */
    s32 mode;                   /* 0x48: 1 when there are two points */
} ReplayBox;

typedef struct ReplayCamera {
    u8 unk0[0x8C];
    s32 boxCount;               /* 0x8C */
    ReplayBox *boxes;           /* 0x90 */
    void *res;                  /* 0x94 */
    void *model;                /* 0x98 */
} ReplayCamera;

void *RaceResource_GetStageCam(void *resource);
void *operator_new(u32 size, s32 fromTail);
void *operator_new_array(u32 size, s32 fromTail);
void *__construct_new_array(void *block, void *ctor, void *dtor, u32 size, u32 count);
void *CReplayCameraBox_ctor(void *self);
void *G3dResource_ctor(void *self, void *data);
void *Model_ctorRes(void *self, void *resource, s32 index);
s32 Model_GetNodeCount(void *self);
s32 Model_GetResNode(void *self, s32 index, ResNode *out);
s32 strncmp(const char *a, const char *b, u32 count);
void Mtx34_SetTrans(Mtx34 *self, const VEC3 *pos);
void Mtx34_RotateY(Mtx34 *self, f32 angle);
void Mtx34_Scale(Mtx34 *self, const VEC3 *scale);
VEC3 Mtx34_MultVec(const Mtx34 *self, const VEC3 *in);

#define DEG_TO_RAD(deg) (3.1415927f * (deg) / 180.0f)

static inline f32 DegToRad(f32 deg) {
    return 3.1415927f * deg / 180.0f;
}
/* Loads the camera data of the course for replays. Every node with a name like "cam01box01" becomes a box: when
 * the racer is inside, the camera stands at the place given by the child nodes. resource is the race resource. */
void CRaceCameraReplay_Load(ReplayCamera *self, void *resource) {
    /* the camera data is stored like a model */
    void *data = RaceResource_GetStageCam(resource);
    void *res = operator_new(4, 1);

    if (res != NULL) {
        res = G3dResource_ctor(res, data);
    }
    self->res = res;

    void *model = operator_new(0x34, 0);

    if (model != NULL) {
        model = Model_ctorRes(model, self->res, 0);
    }
    self->model = model;

    /* one box for each node is more than needed, but always enough */
    s32 nodeCount = Model_GetNodeCount(self->model);

    self->boxes = (ReplayBox *)__construct_new_array(operator_new_array(nodeCount * sizeof(ReplayBox) + 0x10, 0),
                                                     CReplayCameraBox_ctor, NULL, sizeof(ReplayBox), nodeCount);
    self->boxCount = 0;
    for (s32 i = 0; i < nodeCount; i++) {
        ResNode node(NULL);
        ResNode child(NULL);

        if (!Model_GetResNode(self->model, i, &node)) {
            continue;
        }
        const char *name = node.GetName();

        /* "camNNboxNN" */
        if (strncmp(name, "cam", 3) == 0 && strncmp(name + 5, "box", 3) == 0) {
            /* place, size and turn of the box; the course is stored ten times larger than the race uses (0.1) */
            ReplayBox *box = &self->boxes[self->boxCount++];
            VEC3 trans = node.ref().translate;
            VEC3 scale = node.ref().scale;
            VEC3 volumeMin = node.ref().volumeMin;
            VEC3 volumeMax = node.ref().volumeMax;

            box->pos = trans * 0.1f;
            volumeMin.x *= scale.x;
            volumeMin.y *= scale.y;
            volumeMin.z *= scale.z;
            box->min = volumeMin * 0.1f;
            volumeMax.x *= scale.x;
            volumeMax.y *= scale.y;
            volumeMax.z *= scale.z;
            box->max = volumeMax * 0.1f;

            /* angles from degrees to radians */
            VEC3 rotate = node.ref().rotate;

            box->rot.x = DegToRad(rotate.x);
            box->rot.y = DegToRad(rotate.y);
            box->rot.z = DegToRad(rotate.z);

            /* matrix that turns places of the child nodes into places in the course */
            Mtx34 mtx;

            Mtx34_ctor(&mtx);
            Mtx34_SetTrans(&mtx, &trans);
            Mtx34_RotateY(&mtx, DEG_TO_RAD(rotate.y));
            Mtx34_Scale(&mtx, &scale);

            child = node.GetChildNode();

            /* one child: fixed camera (mode 0); two children: the camera moves on the line between them (mode 1) */
            for (s32 j = 0; j < 2; j++) {
                if (!child.IsValid()) {
                    break;
                }
                VEC3 pos = Mtx34_MultVec(&mtx, &child.ref().translate);

                box->cameraPos[j] = pos * 0.1f;
                if (j == 0) {
                    box->mode = 0;
                } else {
                    box->mode = 1;
                }
                child = child.GetNextSibling();
            }
            Mtx34_dtor(&mtx, -1);
        }
    }
}
}
#pragma cplusplus reset
