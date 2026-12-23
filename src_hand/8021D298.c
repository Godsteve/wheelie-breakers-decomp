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
