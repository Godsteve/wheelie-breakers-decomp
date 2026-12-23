s32 Model_SetOutlineIds(void *model, s32 id);

/* Gives the models of the group outline ids, starting at id. Every model gets the same start id; the return
 * value is the one from the last model, or id for an empty group. */
s32 ModelGroup_SetOutlineIds(ModelGroup *self, s32 id) {
    s32 result = id;
    s32 i;

    for (i = 0; i < self->count; i++) {
        result = Model_SetOutlineIds(self->models[i], id);
    }
    return result;
}
