void MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(Mtx34f *mtx, f32 x, f32 y, f32 z);
void PSMTXConcat(Mtx34f *a, Mtx34f *b, Mtx34f *out);

/* Adds a rotation around the X axis to the matrix. 40.743664 turns radians into the library's 256 units per
 * turn. */
void Mtx34_RotateX(Mtx34f *self, f32 radians) {
    Mtx34f rotation;

    MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(&rotation, 40.743664f * radians, 0.0f, 0.0f);
    PSMTXConcat(self, &rotation, self);
}
