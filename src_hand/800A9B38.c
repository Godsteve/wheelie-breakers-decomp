void Model_ClearOutlineIds(void *model);

/* Takes the outline ids away from all models of the group, so they are drawn without the black outline. */
void ModelGroup_ClearOutlineIds(ModelGroup *self) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        Model_ClearOutlineIds(self->models[i]);
    }
}
