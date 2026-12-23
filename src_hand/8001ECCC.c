/* Applies only rotation and scale to a vector, without the position part. Right for directions. v and out may
 * be the same vector. */
void Mtx34_MultVecSR(Mtx34f *self, Vec3f *v, Vec3f *out) {
    f32 x = v->x * self->m[0][0] + v->y * self->m[0][1] + v->z * self->m[0][2];
    f32 y = v->x * self->m[1][0] + v->y * self->m[1][1] + v->z * self->m[1][2];
    f32 z = v->x * self->m[2][0] + v->y * self->m[2][1] + v->z * self->m[2][2];

    out->x = x;
    out->y = y;
    out->z = z;
}
