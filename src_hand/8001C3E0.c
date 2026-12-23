typedef struct Mtx44f { f32 m[4][4]; } Mtx44f;

/* Copies the projection matrix of the layer to out. */
void SceneLayer_GetProjMtx(SceneLayer *self, Mtx44f *out) {
    *out = *(Mtx44f *)self->projMtx;
}
