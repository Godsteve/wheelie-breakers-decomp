void Model_DrawMtx(void *model, void *layer, void *mtx, Vec3f *scale);

/* Draws the model of a projectile. State bit 1 must be off and bit 0x10000 on. */
void Shot_DrawModel(Shot *self, void *layer) {
    if ((self->state & 1) == 0 && self->model != NULL && (self->state & 0x10000) != 0) {
        Model_DrawMtx(self->model, layer, self->drawMtx, &self->modelScale);
    }
}
