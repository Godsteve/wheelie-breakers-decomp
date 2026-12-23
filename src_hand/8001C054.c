/* Sets the up direction of the layer's camera. */
void SceneLayer_SetCameraUp(SceneLayer *self, Vec3f value) {
    f32 z, y, x;

    x = value.x;
    y = value.y;
    z = value.z;

    self->cameraUp.x = x;
    self->cameraUp.y = y;
    self->cameraUp.z = z;
}
