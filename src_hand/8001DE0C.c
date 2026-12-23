/* Sets the position part of the matrix and leaves rotation and scale as they are. */
void Mtx34_SetTransColumn(Mtx34f *self, Vec3f *pos) {
    f32 z, y, x;

    x = pos->x;
    y = pos->y;
    z = pos->z;

    self->m[0][3] = x;
    self->m[1][3] = y;
    self->m[2][3] = z;
}
