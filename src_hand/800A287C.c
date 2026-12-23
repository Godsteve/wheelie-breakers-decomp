extern void *g_graphics;
extern StoryVec3 sScriptDrawOffset;
void *operator_new(u32 size, s32 heap);
void *G3dResource_ctor(void *self, void *data);
void *Model_ctorResByName(void *self, void *resource, void *name);
void Model_SetZTest(void *model, s32 enabled);
void Model_BindAllTextures(void *model, void *resource);
void *memset(void *dst, s32 value, u32 size);

/* Creates the common part of a story object: opens the resource, makes the model and binds its textures. The
 * object is hidden at first. */
s32 CScriptObjBase_Create(CScriptObjBase *self, void *data, void *name) {
    void *resource;
    void *model;

    resource = operator_new(4, 1);
    if (resource != NULL) {
        resource = G3dResource_ctor(resource, data);
    }
    self->res = resource;
    model = operator_new(0x34, 1);
    if (model != NULL) {
        model = Model_ctorResByName(model, self->res, name);
    }
    self->model = model;
    Model_SetZTest(self->model, 1);
    Model_BindAllTextures(self->model, self->res);
    memset(&self->pos, 0, sizeof(self->pos));
    self->visible = 0;
    /* Wide screen: everything is drawn 25% narrower. The variable is called offset, but it is used as a scale. */
    if (M2C_FIELD(g_graphics, u8 *, 0x18) != 0) {
        sScriptDrawOffset.x = 0.75f;
        sScriptDrawOffset.y = sScriptDrawOffset.z = 1.0f;
    } else {
        sScriptDrawOffset.x = sScriptDrawOffset.y = sScriptDrawOffset.z = 1.0f;
    }
    return 1;
}
