typedef struct ScnObj {
    u8 unk0[0xDC];
    Vec3f scale;
} ScnObj;
void SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(void *obj, s32 type, Mtx34f *mtx);
void SceneLayer_AddObject(SceneLayer *layer, void *obj);

/* Places the model with a given matrix and adds it to the layer. scale may be NULL; then the scale stays as it
 * was. */
void Model_DrawMtx(Model *self, SceneLayer *layer, Mtx34f *mtx, Vec3f *scale) {
    SetMtx__Q34nw4r3g3d6ScnObjFQ44nw4r3g3d6ScnObj13ScnObjMtxTypePCQ34nw4r4math5MTX34(self->scnMdl, 0, mtx);
    if (scale != NULL) {
        ScnObj *obj = self->scnMdl;

        if (scale != NULL) {
            obj->scale.x = scale->x;
            obj->scale.y = scale->y;
            obj->scale.z = scale->z;
        }
    }
    SceneLayer_AddObject(layer, self->scnMdl);
}
