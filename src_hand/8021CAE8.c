#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3960);   /* "AnmShp(NW4R)" */

/* Finds a shape change animation in the resource file by its name. The result is empty when the file has none. */
extern "C" ResAnmShp nw4r_g3d_ResFile_GetResAnmShp_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *anmShp = ResDic(&self->ref().topLevel)[ResName(&lbl_802A3960)];

    if (anmShp != NULL) {
        return ResAnmShp(ResDic(anmShp)[name]);
    }
    return ResAnmShp(NULL);
}

}
}
#pragma cplusplus reset
