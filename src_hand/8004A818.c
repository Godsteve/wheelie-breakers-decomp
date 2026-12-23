void *File_GetData(void *file);

/* Returns the file of a model that belongs to an effect, or NULL when the number is out of range. */
void *RaceResource_GetModelEffectFile(RaceResource *self, s32 effectNo) {
    if (effectNo >= 0 && effectNo < self->modelEffectCount) {
        return File_GetData(((void **)self->modelEffects)[effectNo]);
    }
    return NULL;
}
