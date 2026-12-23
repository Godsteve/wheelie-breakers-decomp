/* Copies the view matrix of the layer to out. */
void SceneLayer_GetViewMtx(SceneLayer *self, Mtx34f *out) {
    *out = self->viewMtx;
}
