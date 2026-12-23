#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_WITH_GX_TRANSFORM
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_NAME_DEF(ResNameData_Textures, "Textures(NW4R)");

/* Returns the number of textures in the file. */
extern "C" u32 nw4r_g3d_ResFile_GetResTexNumEntries(const ResFile *self) {
    /* the main list of the file has one folder for each kind of data */
    void *textures = ResDic(&self->ref().topLevel)[ResName(&ResNameData_Textures)];

    if (textures != NULL) {
        return ResDic(textures).GetNumData();
    }
    return 0;
}

}
}
#pragma cplusplus reset
