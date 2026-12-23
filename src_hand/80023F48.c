typedef struct EffectFile { void *defs; void **textures; s32 textureCount; } EffectFile;
typedef struct Effects { void *workBuffer; void *device; void *renderer; EffectFile *files[100]; } Effects;
void BpcTexture_Release(void *renderer, void *texture);
void operator_delete_array(void *memory);
void BpcDef_DestroyGroup(void *defs);
void __dl__FPv(void *memory);

/* Frees a loaded effect file with its textures and definitions. index is its place in the list of 100; an empty
 * place is ignored. */
void EffectManager_UnloadFile(Effects *self, s32 index) {
    s32 i;

    if (index < 0 || index >= 100) {
        return;
    }
    if (self->files[index] == NULL) {
        return;
    }
    for (i = 0; i < self->files[index]->textureCount; i++) {
        /* Give back the textures first, then the list of them and the definitions. */
        BpcTexture_Release(self->renderer, self->files[index]->textures[i]);
    }
    if (self->files[index]->textures != NULL) {
        operator_delete_array(self->files[index]->textures);
        self->files[index]->textures = NULL;
    }
    self->files[index]->textureCount = 0;
    BpcDef_DestroyGroup(self->files[index]->defs);
    if (self->files[index] != NULL) {
        __dl__FPv(self->files[index]);
        self->files[index] = NULL;
    }
}
