/* Returns the point the camera of the layer looks at. */
Vec3f SceneLayer_GetCameraTarget(SceneLayer *self) {
    return self->cameraTarget;
}
