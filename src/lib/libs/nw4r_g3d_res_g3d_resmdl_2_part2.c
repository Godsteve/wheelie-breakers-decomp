/* lib/libs/nw4r_g3d_res_g3d_resmdl_2_part2.c  0x8021D92C-0x8021DA3C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(void **arg0);

/* 8021D92C size 0x34 exact match: dictionary offset in ResMdlData (0x10 bytecode, 0x14 node, 0x18 pos, 0x1C nrm, 0x20 clr, 0x24 texcoord, 0x30 mat, 0x38 shp) */
s32 GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv(void **arg0) {
    s32 temp_r0;
    void *temp_r3;
    void *var_r3;

    temp_r3 = *arg0;
    temp_r0 = M2C_FIELD(temp_r3, s32 *, 0x30);
    if (temp_r0 != 0) {
        var_r3 = temp_r3 + temp_r0;
    } else {
        var_r3 = NULL;
    }
    if (var_r3 != NULL) {
        return M2C_FIELD(var_r3, s32 *, 4);
    }
    return 0;
}

/* 8021D960 size 0x54 likely: dictionary offset in ResMdlData (0x10 bytecode, 0x14 node, 0x18 pos, 0x1C nrm, 0x20 clr, 0x24 texcoord, 0x30 mat, 0x38 shp) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

/* Finds a shape (part of the mesh) of the model by its number. */
extern "C" ResShp GetResShp__Q34nw4r3g3d6ResMdlCFi(const ResMdl *self, int index) {
    return ResShp(self->ofs_to_obj<ResDic>(self->ref().ofsShpDic)[index]);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021D9B4 size 0x54 likely: dictionary offset in ResMdlData (0x10 bytecode, 0x14 node, 0x18 pos, 0x1C nrm, 0x20 clr, 0x24 texcoord, 0x30 mat, 0x38 shp) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

/* Finds a shape (part of the mesh) of the model by its number. The same as 8021D960 for unsigned numbers. */
extern "C" ResShp GetResShp__Q34nw4r3g3d6ResMdlCFUl(const ResMdl *self, u32 index) {
    return ResShp(self->ofs_to_obj<ResDic>(self->ref().ofsShpDic)[(int)index]);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021DA08 size 0x34 likely: dictionary offset in ResMdlData (0x10 bytecode, 0x14 node, 0x18 pos, 0x1C nrm, 0x20 clr, 0x24 texcoord, 0x30 mat, 0x38 shp) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

/* Returns the number of shapes in the model. */
extern "C" u32 GetResShpNumEntries__Q34nw4r3g3d6ResMdlCFv(const ResMdl *self) {
    return self->ofs_to_obj<ResDic>(self->ref().ofsShpDic).GetNumData();
}

}
}
#pragma cplusplus reset
#pragma pop
