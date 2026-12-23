void *memset(void *dst, s32 value, u32 size);

/* Sets the text pane set to empty without freeing anything. */
void CTextPaneSet_Init(CTextPaneSet *self) {
    memset(&self->pos, 0, sizeof(Vec3f));
    self->panes = NULL;
    self->count = 0;
}
