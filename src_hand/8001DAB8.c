void PSMTXInverse(Mtx34f *src, Mtx34f *dst);

/* Replaces the matrix by its inverse. */
void Mtx34_Inverse(Mtx34f *self) {
    PSMTXInverse(self, self);
}
