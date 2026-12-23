/* game/engine/system_model__80024CC0.c: Model_Draw. Belongs to game/engine/system_model.c, kept apart because its declarations differ from its neighbours'. */
/* 80024CC0 size 0x98 proven: builds matrix from own transform, adds to a layer */
#include "wb/engine.h"

typedef struct ScnObj {
    u8 unk0[0xDC];
    Vec3f scale;
} ScnObj;
void Mtx34_ctor(Mtx34f *self);
void Mtx34_SetTrans(Mtx34f *self, Vec3f *pos);
void Mtx34_RotateXYZ(Mtx34f *self, Vec3f *rot);
void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(void *obj, s32 type, Mtx34f *mtx);
void SceneLayer_AddObject(SceneLayer *layer, void *obj);
void Mtx34_dtor(Mtx34f *self, s32 inCharge);

/* Places the model with its own position, rotation and scale and adds it to the layer. The layer draws it later
 * in the frame. */
void Model_Draw(Model *self, SceneLayer *layer) {
    Mtx34f mtx;
    ScnObj *obj;

    Mtx34_ctor(&mtx);
    Mtx34_SetTrans(&mtx, &self->pos);
    Mtx34_RotateXYZ(&mtx, &self->rot);
    SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(self->scnMdl, 0, &mtx);
    obj = self->scnMdl;
    obj->scale.x = self->scale.x;
    obj->scale.y = self->scale.y;
    obj->scale.z = self->scale.z;
    SceneLayer_AddObject(layer, self->scnMdl);
    Mtx34_dtor(&mtx, -1);
}
