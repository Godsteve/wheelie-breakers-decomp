/* Multiplies two quaternions: out = a * b, the rotation b followed by a. out may be the same as a or b. */
void Quat_Mult(Quatf *out, Quatf *a, Quatf *b) {
    f32 x = a->w * b->x + a->x * b->w + a->y * b->z - a->z * b->y;
    f32 y = a->w * b->y + a->y * b->w + a->z * b->x - a->x * b->z;
    f32 z = a->w * b->z + a->z * b->w + a->x * b->y - a->y * b->x;
    f32 w = a->w * b->w - a->x * b->x - a->y * b->y - a->z * b->z;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}
