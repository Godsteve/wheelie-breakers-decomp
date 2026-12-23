s32 G3dResource_IsValid(void *resource);
void *Memory_GetAllocator(void);
void *Construct__Q34nw4r3g3d6ScnMdlFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdlUli(void *allocator, void *outSize, void **resMdl, u32 option, s32 viewCount);
void *G3dResource_GetResMdlByIndex(void *resource, s32 index);
void *operator_new(u32 size, s32 heap);
void *G3dResource_ctor(void *self, void *file);

/* Creates a model from a loaded file, choosing the model inside it by number. It makes its own resource object
 * and owns it (flag 1). When the file is not valid, scnMdl is NULL. */
Model *Model_ctorFile(Model *self, void *file, s32 index) {
    Vec3f scale;
    Vec3f rot;
    Vec3f pos;
    void *resMdl;
    void *resource;

    self->resMdl = NULL;
    resource = operator_new(4, 0);
    if (resource != NULL) {
        resource = G3dResource_ctor(resource, file);
    }
    self->resFile = resource;
    if (G3dResource_IsValid(resource)) {
        self->resMdl = G3dResource_GetResMdlByIndex(self->resFile, index);
        resMdl = self->resMdl;
        /* Create the g3d scene object for up to 4 views. */
        self->scnMdl = Construct__Q34nw4r3g3d6ScnMdlFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdlUli(Memory_GetAllocator(), NULL, &resMdl, 0x18C, 4);
    } else {
        self->scnMdl = NULL;
    }
    self->flags = 1;
    /* Start at the origin, no rotation, scale 1. */
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
    rot.x = 0.0f;
    rot.y = 0.0f;
    rot.z = 0.0f;
    self->rot.x = rot.x;
    self->rot.y = rot.y;
    self->rot.z = rot.z;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    self->scale.x = scale.x;
    self->scale.y = scale.y;
    self->scale.z = scale.z;
    return self;
}

