/* Sets the scale of the effect. */
void Effect_SetScale(Effect *self, Vec3f scale) {
    f32 z, y, x;

    x = scale.x;
    y = scale.y;
    z = scale.z;

    self->scale.x = x;
    self->scale.y = y;
    self->scale.z = z;
}
