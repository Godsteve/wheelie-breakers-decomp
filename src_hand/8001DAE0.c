void MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(Mtx34f *mtx, f32 x, f32 y, f32 z);

/* Makes a rotation matrix from three angles in radians. */
void Mtx34_SetRotXYZRadV(Mtx34f *self, Vec3f *radians) {
    f32 x, y, z;
    z = radians->z;
    y = radians->y;
    x = radians->x;
    /* The library counts 256 units per full turn; 40.743664 = 256 / (2 * pi). */
    MTX34RotXYZFIdx__Q24nw4r4mathFPQ34nw4r4math5MTX34fff(self, 40.743664f * x, 40.743664f * y, 40.743664f * z);
}
