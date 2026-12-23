/* lib/libs/nw4r_g3d_g3d_scnroot.c  0x8023B8F8-0x8023B958. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8023B8F8 size 0x60 likely: vtable 802A4158 slot order */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

namespace std {
template <typename It, typename Less> void sort(It first, It last, Less less);
}

namespace nw4r {
namespace g3d {
namespace {
bool LessByGetValueForSortOpa(const ScnObj *a, const ScnObj *b) {
    int priorityA = a->priorityOpa;
    int priorityB = b->priorityOpa;

    if (priorityA == priorityB) {
        return a->GetValueForSortOpa() < b->GetValueForSortOpa();
    }
    return priorityA < priorityB;
}
bool LessByGetValueForSortXlu(const ScnObj *a, const ScnObj *b) {
    int priorityA = a->priorityXlu;
    int priorityB = b->priorityXlu;

    if (priorityA == priorityB) {
        return a->GetValueForSortXlu() < b->GetValueForSortXlu();
    }
    return priorityA < priorityB;
}
}
}
}

struct G3DScnObjGather {
    /* 0x00 */ void *vtable;
    /* 0x04 */ ScnObj **opa;
    /* 0x08 */ ScnObj **xlu;
    /* 0x0C */ u32 capacity;
    /* 0x10 */ u32 numOpa;
    /* 0x14 */ u32 numXlu;
};

/* Sorts the collected scene objects before drawing: first the opaque ones, then the transparent ones. */
extern "C" void nw4r_g3d_G3DScnObjGather_Sort(G3DScnObjGather *self) {
    std::sort(self->opa, self->opa + self->numOpa, LessByGetValueForSortOpa);
    std::sort(self->xlu, self->xlu + self->numXlu, LessByGetValueForSortXlu);
}

#pragma cplusplus reset
#pragma pop
