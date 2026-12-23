#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

typedef int (*LODFunc)(const ScnLOD *self, u32 param, void *info);

struct ScnLODData {
    /* 0x00 */ u8 unk00[0xE8];
    /* 0xE8 */ LODFunc func;                   /* picks the child that is drawn */
};

/* Sets the function that chooses the level of detail of this group. */
extern "C" void nw4r_g3d_ScnLOD_SetLODFunc(ScnLODData *self, LODFunc func) {
    self->func = func;
}

#pragma cplusplus reset
