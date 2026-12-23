void Model_SetAlpha(void *model, u8 alpha);

/* Sets the same transparency for all models of the group. */
void ModelGroup_SetAlpha(ModelGroup *self, u8 alpha) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        Model_SetAlpha(self->models[i], alpha);
    }
}
