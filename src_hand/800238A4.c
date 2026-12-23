/* Sets the rotation of the effect. Clearing flag 1 makes it use pos, rot and scale instead of the matrix. */
void Effect_SetRot(Effect *self, Vec3f value) {
    f32 z, y, x;

    x = value.x;
    y = value.y;
    z = value.z;

    self->rot.x = x;
    self->rot.y = y;
    self->rot.z = z;
    self->flags &= ~1;
}
