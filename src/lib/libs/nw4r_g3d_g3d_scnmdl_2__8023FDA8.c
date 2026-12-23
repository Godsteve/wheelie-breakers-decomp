/* lib/libs/nw4r_g3d_g3d_scnmdl_2__8023FDA8.c: SetAnmObj__Q34nw4r3g3d6ScnMdlFPQ34nw4r3g3d6AnmObjQ44nw4r3g3d12ScnMdlSimple10AnmObjType. Belongs to lib/libs/nw4r_g3d_g3d_scnmdl_2.c, kept apart because its declarations differ from its neighbours'. */
/* 8023FDA8 size 0x164 likely: vtable 802A4238, per-material copied buffers */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

/* Based on nw4r/g3d/g3d_scnmdl.cpp of doldecomp/ogws (CC0), changed to what this game does. */

/* the class name "AnmObjShp" */
extern "C" const nw4r::g3d::G3dObj::ResNameDataT<sizeof("AnmObjShp")> lbl_802659B0;

namespace nw4r {
namespace g3d {

/* Returns the object as a shape animation, or NULL when it is something else. Every class of the library carries its
   name, and the address of the name serves as the type number. */
inline AnmObjShp* CastToAnmObjShp(G3dObj* obj) {
    return (obj != NULL && obj->IsDerivedFrom(G3dObj::TypeObj(lbl_802659B0))) ? static_cast<AnmObjShp*>(obj) : NULL;
}

/* Gives the model an animation. This class only takes care of shape animations, all others are left to the base
 * class. An animation has to be bound to the model first, and it can only belong to one model at a time. */
bool ScnMdl::SetAnmObj(AnmObj* obj, AnmObjType type) {
    if (obj != NULL && obj->GetParent() == NULL) {
        if (type == ANMOBJTYPE_SHP || type == ANMOBJTYPE_NOT_SPECIFIED) {
            AnmObjShp* shp = CastToAnmObjShp(obj);

            if (shp != NULL) {
                if (!shp->IsBound()) {
                    return false;
                }

                if (mpAnmObjShp != NULL) {
                    RemoveAnmObj(mpAnmObjShp);
                }

                mpAnmObjShp = shp;
                shp->G3dProc(G3DPROC_ATTACH_PARENT, 0, this);

                /* From now on the vertex tables are filled by the animation, so they are worth using. */
                mReplacement.flag &= ~DrawResMdlReplacement::FLAG_IGNORE_VTX_TABLES;
                return true;
            } else {
                if (type == ANMOBJTYPE_NOT_SPECIFIED) {
                    return ScnMdlSimple::SetAnmObj(obj, type);
                }

                return false;
            }
        } else {
            return ScnMdlSimple::SetAnmObj(obj, type);
        }
    }

    return false;
}

} // namespace g3d
} // namespace nw4r
