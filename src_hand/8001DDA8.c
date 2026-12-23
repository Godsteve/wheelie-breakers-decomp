void PSMTXIdentity(Mtx34f *mtx);
void PSMTXTransApply(Mtx34f *src, Mtx34f *dst, f32 x, f32 y, f32 z);
void PSMTXConcat(Mtx34f *a, Mtx34f *b, Mtx34f *out);

/* Adds a translation to the matrix. The offset is measured along the matrix's own axes, not the world axes. */
void Mtx34_Translate(Mtx34f *self, Vec3f *offset) {
    Mtx34f tmp;

    PSMTXIdentity(&tmp);
    PSMTXTransApply(&tmp, &tmp, offset->x, offset->y, offset->z);
    PSMTXConcat(self, &tmp, self);
}
