#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_NAME_DEF(ResNameData_AnmTexPat, "AnmTexPat(NW4R)");

/* Finds a texture change animation in the resource file by its number. The result is empty when the file has
 * none. */
extern "C" ResAnmTexPat nw4r_g3d_ResFile_GetResAnmTexPat_idx(const ResFile *self, int index) {
    /* the main list of the file has one folder for each kind of data */
    void *anmTexPat = ResDic(&self->ref().topLevel)[ResName(&ResNameData_AnmTexPat)];

    if (anmTexPat != NULL) {
        return ResAnmTexPat(ResDic(anmTexPat)[index]);
    }
    return ResAnmTexPat(NULL);
}

}
}
#pragma cplusplus reset
