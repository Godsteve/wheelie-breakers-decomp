#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_WITH_GX_TRANSFORM
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3900);   /* "AnmClr(NW4R)" */

/* Returns the number of material colour animations in the file. */
extern "C" u32 nw4r_g3d_ResFile_GetResAnmClrNumEntries(const ResFile *self) {
    /* the main list of the file has one folder for each kind of data */
    void *anmClr = ResDic(&self->ref().topLevel)[ResName(&lbl_802A3900)];

    if (anmClr != NULL) {
        return ResDic(anmClr).GetNumData();
    }
    return 0;
}

}
}
#pragma cplusplus reset
