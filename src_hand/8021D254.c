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
