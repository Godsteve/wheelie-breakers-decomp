void PSMTXIdentity(Mtx34f *mtx);
void PSMTXScaleApply(Mtx34f *src, Mtx34f *dst, f32 x, f32 y, f32 z);

/* Makes a matrix that only scales by x, y and z. */
void Mtx34_SetScaleXYZ(Mtx34f *self, f32 x, f32 y, f32 z) {
    Vec3f scale;

    scale.x = x;
    scale.y = y;
    scale.z = z;
    PSMTXIdentity(self);
    PSMTXScaleApply(self, self, scale.x, scale.y, scale.z);
}
