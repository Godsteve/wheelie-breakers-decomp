void *memcpy(void *dst, const void *src, u32 size);

/* Places a card thumbnail: copies the new position over the stored one. */
void CCardThumb_SetPos(CCardThumb *self, const Vec3f *pos) {
    memcpy(&self->pos, pos, sizeof(Vec3f));
}
