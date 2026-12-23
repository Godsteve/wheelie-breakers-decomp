/* Sets the position of the effect. Clearing flag 1 makes it use pos, rot and scale instead of the matrix. */
void Effect_SetPos(Effect *self, Vec3f value) {
    f32 z, y, x;

    x = value.x;
    y = value.y;
    z = value.z;

    self->pos.x = x;
    self->pos.y = y;
    self->pos.z = z;
    self->flags &= ~1;
}
