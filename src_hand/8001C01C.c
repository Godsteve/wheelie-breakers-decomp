/* Sets the camera position of the layer. */
void SceneLayer_SetCameraPos(SceneLayer *self, Vec3f value) {
    f32 z, y, x;

    x = value.x;
    y = value.y;
    z = value.z;

    self->cameraPos.x = x;
    self->cameraPos.y = y;
    self->cameraPos.z = z;
}
