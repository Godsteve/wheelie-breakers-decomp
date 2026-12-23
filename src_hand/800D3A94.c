void *memset(void *dst, s32 value, u32 size);
void operator_delete_array(void *ptr);

/* Frees the text panes and sets the set to empty, so it can be filled again. */
void CTextPaneSet_Clear(CTextPaneSet *self) {
    if (self->panes != NULL) {
        if (self->panes != NULL) {
            /* the memory block starts 0x10 bytes before the first pane (header of the array) */
            operator_delete_array((u8 *)self->panes - 0x10);
        }
        self->panes = NULL;
    }
    memset(&self->pos, 0, sizeof(Vec3f));
    self->panes = NULL;
    self->count = 0;
}
