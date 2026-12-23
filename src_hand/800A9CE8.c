void Model_ResetMaterials(void *model);

/* Restores the original materials of all models, which undoes the changes of colour and transparency. */
void ModelGroup_ResetMaterials(ModelGroup *self) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        Model_ResetMaterials(self->models[i]);
    }
}
