/* lib/libs/nw4r_g3d_res_g3d_resmdl.c  0x8021D254-0x8021D2DC. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8021D254 size 0x44 exact match: looked up with NodeTree / NodeMix */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

/* Finds a byte code of the model by its name. Byte codes are lists of steps for calculating the matrices or
 * drawing the model. */
extern "C" ResByteCode GetResByteCode__Q34nw4r3g3d6ResMdlCFPCc(const ResMdl *self, const char *name) {
    return ResByteCode(self->ofs_to_obj<ResDic>(self->ref().ofsByteCodeDic)[name]);
}

}
}
#pragma cplusplus reset
#pragma pop

/* 8021D298 size 0x44 exact match: dictionary offset in ResMdlData (0x10 bytecode, 0x14 node, 0x18 pos, 0x1C nrm, 0x20 clr, 0x24 texcoord, 0x30 mat, 0x38 shp) */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
namespace nw4r {
namespace g3d {

/* Finds a node (bone) of the model by its name. */
extern "C" ResNode GetResNode__Q34nw4r3g3d6ResMdlCFPCc(const ResMdl *self, const char *name) {
    return ResNode(self->ofs_to_obj<ResDic>(self->ref().ofsNodeDic)[name]);
}

}
}
#pragma cplusplus reset
#pragma pop
