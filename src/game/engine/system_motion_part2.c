/* game/engine/system_motion_part2.c  0x800259D4-0x80025B2C. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 Motion_GetAnmObj(Motion *self);

/* 800259D4 size 0x8 proven: returns field 4 */
s32 Motion_GetAnmObj(Motion *self) {
    return (s32) self->anmObj;
}

/* 800259DC size 0x6C proven: current frame >= frame count */
#pragma cplusplus on
class AnmObj {
public:
    virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual f32 GetFrame() const; /* 0x20 */
};

/* Returns 1 when the animation has reached its last frame. */
extern "C" int Motion_IsFinished(Motion *self) {
    return ((AnmObj *)self->anmObj)->GetFrame() >= self->frameCount;
}
#pragma cplusplus reset

/* 80025A48 size 0xE4 tested: live test: The code compares the squared camera distance with 225 (15 units). Live: 0 for the player's own rider, 1 for the seven others. It is only used as the detail-level callback of the bike and r */
#pragma push
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma cplusplus on
typedef struct TypeObj { void *info; } TypeObj;
class ScnObj {
public:
    virtual int IsDerivedFrom(TypeObj type) const;
};
typedef struct ScnObjData { void *vtable; ScnObjData *parent; u8 unk8[0x40]; f32 posX; u8 unk4C[0xC]; f32 posY; u8 unk5C[0xC]; f32 posZ; } ScnObjData;
class Vec3 {
public:
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 fx, f32 fy, f32 fz) : x(fx), y(fy), z(fz) {}
};
extern "C" {
extern u8 nw4r_g3d_ScnRoot_typeObj[];
void *GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(void *scnRoot);
void GetPosition__Q34nw4r3g3d6CameraCFPQ34nw4r4math4VEC3(void **camera, Vec3 *pos);
f32 PSVECSquareDistance(Vec3 *a, Vec3 *b);

static inline ScnObjData *GetScnRoot(ScnObjData *object) {
    ScnObjData *root;
    int isRoot;

    root = object;
    while (root->parent != NULL) {
        root = root->parent;
    }
    isRoot = 0;
    if (root != NULL) {
        TypeObj type;

        type.info = nw4r_g3d_ScnRoot_typeObj;
        if (((ScnObj *)root)->IsDerivedFrom(type)) {
            isRoot = 1;
        }
    }
    return isRoot ? root : NULL;
}

/* Returns 1 when the scene object is more than 15 units away from the current camera. */
s32 ScnObj_IsFarFromCamera(ScnObjData *object) {
    Vec3 objectPos(object->posX, object->posY, object->posZ);
    Vec3 cameraPos;
    void *camera;

    /* The camera belongs to the scene root the object is in. */
    camera = GetCurrentCamera__Q34nw4r3g3d7ScnRootFv(GetScnRoot(object));
    GetPosition__Q34nw4r3g3d6CameraCFPQ34nw4r4math4VEC3(&camera, &cameraPos);
    /* 225 = 15 * 15; the squares are compared to save the square root. */
    if (PSVECSquareDistance(&cameraPos, &objectPos) > 225.0f) {
        return 1;
    }
    return 0;
}
}
#pragma cplusplus reset
#pragma pop
