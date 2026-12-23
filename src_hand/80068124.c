void __destroy_new_array(void *block, void *dtor);
void *HitNode_dtor(HitNode *self, s32 mode);

/* Destructor of the course collision data. Frees the box nodes and the buffer; with mode above 0 the object
 * itself too. */
void *StageHit_dtor(StageHit *self, s32 mode) {
    if (self != NULL) {
        if (self->nodes != NULL) {
            __destroy_new_array(self->nodes, HitNode_dtor);
            self->nodes = NULL;
        }
        if (self->buffer != NULL) {
            operator_delete_array(self->buffer);
            self->buffer = NULL;
        }
        if (mode > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}
