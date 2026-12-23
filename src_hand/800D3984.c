void *memset(void *dst, s32 value, u32 size);

/* Constructor of a set of text panes: position 0 and no panes. */
CTextPaneSet *CTextPaneSet_ctor(CTextPaneSet *self) {
    memset(&self->pos, 0, sizeof(Vec3f));
    self->panes = NULL;
    self->count = 0;
    return self;
}
