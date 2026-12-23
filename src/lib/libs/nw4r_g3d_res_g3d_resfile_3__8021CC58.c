/* lib/libs/nw4r_g3d_res_g3d_resfile_3__8021CC58.c: nw4r_g3d_ResFile_GetResAnmScn_idx. Belongs to lib/libs/nw4r_g3d_res_g3d_resfile_3.c, kept apart because its declarations differ from its neighbours'. */
/* 8021CC58 size 0x98 proven: own dictionary-name string (3DModels / Textures / Anm...) */
#include "wb/libs.h"

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

WB_RES_NAME_DEF(ResNameData_AnmScn, "AnmScn(NW4R)");

/* Finds a scene animation (lights, fog and cameras) by its number. The result is empty when the file has none. */
extern "C" ResAnmScn nw4r_g3d_ResFile_GetResAnmScn_idx(const ResFile *self, int index) {
    /* the main list of the file has one folder for each kind of data */
    void *anmScn = ResDic(&self->ref().topLevel)[ResName(&ResNameData_AnmScn)];

    if (anmScn != NULL) {
        return ResAnmScn(ResDic(anmScn)[index]);
    }
    return ResAnmScn(NULL);
}

}
}
#pragma cplusplus reset
