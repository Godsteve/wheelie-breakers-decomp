void *memset(void *dst, s32 value, u32 size);
void operator_delete_array(void *ptr);
void __dl__FPv(void *ptr);

/* Destructor of a set of text panes. flag > 0 also frees the object itself. */
CTextPaneSet *CTextPaneSet_dtor(CTextPaneSet *self, s32 flag) {
    if (self != NULL) {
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
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
