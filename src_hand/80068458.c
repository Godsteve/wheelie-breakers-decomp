void *operator_new_array(u32 size, s32 heap);

/* Makes a group from an array of collision objects by storing a pointer to each of them. */
void HitGroup_Init(HitGroup *self, s32 count, StageHit *hits) {
    s32 i;

    self->count = count;
    self->hits = operator_new_array(count * sizeof(StageHit *), 0);
    for (i = 0; i < count; i++) {
        self->hits[i] = &hits[i];
    }
}
