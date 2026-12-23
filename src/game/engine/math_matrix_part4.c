/* game/engine/math_matrix_part4.c  0x8001ED68-0x8001EDB0. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

Mtx34f *Mtx34_MultAssign(Mtx34f *self, Mtx34f *other);
void Mtx34_MultVec(s32 arg0, s32 arg1, s32 arg2);
void PSMTXConcat(Mtx34f *a, Mtx34f *b, Mtx34f *out);
M2C_UNK PSMTXMultVec(s32, s32, s32);

/* 8001ED68 size 0x14 proven: calls PSMTXMultVec */
void Mtx34_MultVec(s32 arg0, s32 arg1, s32 arg2) {
    PSMTXMultVec(arg1, arg2, arg0);
}

/* 8001ED7C size 0x34 proven: concatenates in place */
/* Multiplies the matrix by other (self = self * other) and returns self. */
Mtx34f *Mtx34_MultAssign(Mtx34f *self, Mtx34f *other) {
    PSMTXConcat(self, other, self);
    return self;
}
