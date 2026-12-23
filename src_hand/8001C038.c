/* Sets the point the camera of the layer looks at. */
void SceneLayer_SetCameraTarget(SceneLayer *self, Vec3f value) {
    f32 z, y, x;

    x = value.x;
    y = value.y;
    z = value.z;

    self->cameraTarget.x = x;
    self->cameraTarget.y = y;
    self->cameraTarget.z = z;
}
