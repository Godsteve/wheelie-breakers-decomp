void Model_BlendColor(void *model, s32 r, s32 g, s32 b);

/* Blends the given colour into all models of the group. */
void ModelGroup_BlendColor(ModelGroup *self, s32 r, s32 g, s32 b) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        Model_BlendColor(self->models[i], r, g, b);
    }
}
