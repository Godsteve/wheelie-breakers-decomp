void *memset(void *dst, s32 value, u32 size);

/* Constructor of a card picture: no model, no card (id -1), position 0. */
CCardThumb *CCardThumb_ctor(CCardThumb *self) {
    self->model = NULL;
    self->cardId = -1;
    self->unk1E = 0;
    memset(&self->pos, 0, sizeof(Vec3f));
    memset(self->anims, 0, sizeof(self->anims));
    return self;
}
