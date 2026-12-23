void PSMTXIdentity(Mtx34f *mtx);
void PSMTXScaleApply(Mtx34f *src, Mtx34f *dst, f32 x, f32 y, f32 z);
void PSMTXConcat(Mtx34f *a, Mtx34f *b, Mtx34f *out);

/* Adds a scaling to the matrix. It is applied before the transform that is already there. */
void Mtx34_Scale(Mtx34f *self, Vec3f *scale) {
    Mtx34f tmp;

    PSMTXIdentity(&tmp);
    PSMTXScaleApply(&tmp, &tmp, scale->x, scale->y, scale->z);
    PSMTXConcat(self, &tmp, self);
}
