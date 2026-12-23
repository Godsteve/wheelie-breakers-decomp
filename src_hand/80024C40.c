s32 G3dResource_GetResTexNumEntries(void *resource);
void *G3dResource_GetResTexByIndex(void *resource, s32 index);
void nw4r_g3d_ResMdl_BindTexture(void **resMdl, void **resTex);

/* Connects every texture of a resource with the model, so models can use textures from another file. */
void Model_BindAllTextures(Model *self, void *resource) {
    s32 count = G3dResource_GetResTexNumEntries(resource);
    s32 i;

    for (i = 0; i < count; i++) {
        void *texture = G3dResource_GetResTexByIndex(resource, i);

        nw4r_g3d_ResMdl_BindTexture(&self->resMdl, &texture);
    }
}
