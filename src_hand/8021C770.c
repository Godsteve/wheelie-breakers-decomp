#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

extern "C" WB_RES_NAME(lbl_802A3900);   /* "AnmClr(NW4R)" */

/* Finds a material colour animation in the resource file by its name. The result is empty when the file has
 * none. */
extern "C" ResAnmClr nw4r_g3d_ResFile_GetResAnmClr_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *anmClr = ResDic(&self->ref().topLevel)[ResName(&lbl_802A3900)];

    if (anmClr != NULL) {
        return ResAnmClr(ResDic(anmClr)[name]);
    }
    return ResAnmClr(NULL);
}

}
}
#pragma cplusplus reset
