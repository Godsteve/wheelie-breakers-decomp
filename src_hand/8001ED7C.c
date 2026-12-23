void PSMTXConcat(Mtx34f *a, Mtx34f *b, Mtx34f *out);

/* Multiplies the matrix by other (self = self * other) and returns self. */
Mtx34f *Mtx34_MultAssign(Mtx34f *self, Mtx34f *other) {
    PSMTXConcat(self, other, self);
    return self;
}
