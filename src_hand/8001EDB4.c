/* Copies a quaternion. */
void Quat_Copy(Quatf *self, Quatf *other) {
    f32 w, z, y, x;

    x = other->x;
    y = other->y;
    z = other->z;
    w = other->w;

    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}
