#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_NAME_DEF(ResNameData_Models, "3DModels(NW4R)");

/* Finds a model in the resource file by its name. The result is empty when the file has none. */
extern "C" ResMdl nw4r_g3d_ResFile_GetResMdl_str(const ResFile *self, const char *name) {
    /* the main list of the file has one folder for each kind of data */
    void *models = ResDic(&self->ref().topLevel)[ResName(&ResNameData_Models)];

    if (models != NULL) {
        return ResMdl(ResDic(models)[name]);
    }
    return ResMdl(NULL);
}

}
}
#pragma cplusplus reset
