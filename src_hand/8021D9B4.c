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
