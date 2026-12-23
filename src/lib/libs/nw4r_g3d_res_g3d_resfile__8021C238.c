/* lib/libs/nw4r_g3d_res_g3d_resfile__8021C238.c: nw4r_g3d_ResFile_GetResMdlNumEntries. Belongs to lib/libs/nw4r_g3d_res_g3d_resfile.c, kept apart because its declarations differ from its neighbours'. */
/* 8021C238 size 0x6C proven: own dictionary-name string (3DModels / Textures / Anm...) */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define WB_WITH_GX_TRANSFORM
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_NAME_DEF(ResNameData_Models, "3DModels(NW4R)");

/* Returns the number of models in the file. */
extern "C" u32 nw4r_g3d_ResFile_GetResMdlNumEntries(const ResFile *self) {
    /* the main list of the file has one folder for each kind of data */
    void *models = ResDic(&self->ref().topLevel)[ResName(&ResNameData_Models)];

    if (models != NULL) {
        return ResDic(models).GetNumData();
    }
    return 0;
}

}
}
#pragma cplusplus reset
