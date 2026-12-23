void Model_SetColor(void *model, s32 r, s32 g, s32 b);

/* Sets the same colour for all models of the group. */
void ModelGroup_SetColor(ModelGroup *self, s32 r, s32 g, s32 b) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        Model_SetColor(self->models[i], r, g, b);
    }
}
