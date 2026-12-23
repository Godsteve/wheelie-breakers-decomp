#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_NAME_DEF(ResNameData_Textures, "Textures(NW4R)");

/* Finds a texture in the resource file by its name. The result is empty when the file has none. */
extern "C" ResTex nw4r_g3d_ResFile_GetResTex_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *textures = ResDic(&self->ref().topLevel)[ResName(&ResNameData_Textures)];

    if (textures != NULL) {
        return ResTex(ResDic(textures)[name]);
    }
    return ResTex(NULL);
}

}
}
#pragma cplusplus reset
