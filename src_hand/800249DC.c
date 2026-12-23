s32 G3dResource_IsValid(void *resource);
void *Memory_GetAllocator(void);
void *Construct__Q34nw4r3g3d6ScnMdlFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdlUli(void *allocator, void *outSize, void **resMdl, u32 option, s32 viewCount);
void *G3dResource_GetResMdlByName(void *resource, char *name);

/* Creates a model from a resource that already exists, choosing the model by name. The resource is shared, so
 * the owner flag is not set. */
Model *Model_ctorResByName(Model *self, void *resource, char *name) {
    Vec3f scale;
    Vec3f rot;
    Vec3f pos;
    void *resMdl;

    self->resMdl = NULL;
    self->resFile = resource;
    if (G3dResource_IsValid(resource)) {
        self->resMdl = G3dResource_GetResMdlByName(self->resFile, name);
        if (self->resMdl != NULL) {
            resMdl = self->resMdl;
            self->scnMdl = Construct__Q34nw4r3g3d6ScnMdlFP12MEMAllocatorPUlQ34nw4r3g3d6ResMdlUli(Memory_GetAllocator(), NULL, &resMdl, 0x18C, 4);
        } else {
            self->scnMdl = NULL;
            /* Marks "name not found". */
            self->flags |= 0x10000000;
        }
    } else {
        self->scnMdl = NULL;
    }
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
