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
