/* lib/libs/nw4r_g3d_g3d_scnlod__80240424.c: G3dProc__Q34nw4r3g3d6ScnLODFUlUlPv. Belongs to lib/libs/nw4r_g3d_g3d_scnlod.c, kept apart because its declarations differ from its neighbours'. */
/* 80240424 size 0x26C likely: vtable 802A4280, RTTI type string ScnLOD */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

namespace nw4r {
namespace g3d {

/* A group that only shows one of its children at a time. A function of the game picks the child, usually by the
 * distance to the camera: near objects get the detailed model, far ones a simple one ("level of detail"). */
class ScnLOD : public ScnGroup {
public:
    /* returns the number of the child to show, or a negative number for none */
    typedef int (*LODFunc)(ScnLOD* lod);

    static ScnLOD* Construct(MEMAllocator* allocator, library_u32* size, library_u32 maxNumChildren, LODFunc func);

    ScnLOD(MEMAllocator* allocator, ScnObj** children, u32 maxNumChildren, LODFunc func)
        : ScnGroup(allocator, children, maxNumChildren), mFunc(func), mSelected(NULL), mSelectedBy(0) {}

    virtual void G3dProc(u32 task, u32 param, void* info);
    virtual ~ScnLOD() {}

    /* who has asked for a choice; also the value of mSelectedBy while the choice is valid */
    enum Reason {
        REASON_CALC_VIEW = 1,
        REASON_DRAW = 2
    };
    void Switch(u32 reason);

private:
    LODFunc mFunc;        // at 0xE8
    ScnObj* mSelected;    // at 0xEC, the child that is shown
    u32 mSelectedBy;      // at 0xF0
};

/* The switchboard of the group. Only the chosen child is drawn and gets its view matrix; everything else goes to all
 * children as in an ordinary group. */
void ScnLOD::G3dProc(u32 task, u32 param, void* info) {
    if (IsG3dProcDisabled(task)) {
        return;
    }

    switch (task) {
    case G3DPROC_GATHER_SCNOBJ: {
        IScnObjGather* collection = static_cast<IScnObjGather*>(info);
        Switch(REASON_DRAW);

        if (mSelected != NULL) {
            IScnObjGather::CullingStatus status = collection->Add(this, false, false);

            if (status == IScnObjGather::CULLINGSTATUS_INTERSECT) {
                mSelected->G3dProc(task, param, info);
            } else if (status == IScnObjGather::CULLINGSTATUS_INSIDE) {
                /* The whole group is in the picture, so the child does not have to be tested again. */
                const math::FRUSTUM* frustum = gpCullingFrustum;
                gpCullingFrustum = NULL;
                mSelected->G3dProc(task, param, info);
                gpCullingFrustum = frustum;
            }
        }
        break;
    }

    case G3DPROC_CALC_VIEW:
        CheckCallback_CALC_VIEW(CALLBACK_TIMING_A, param, info);
        CalcViewMtx(static_cast<const math::MTX34*>(info));
        CheckCallback_CALC_VIEW(CALLBACK_TIMING_B, param, info);

        Switch(REASON_CALC_VIEW);
        if (mSelected != NULL) {
            mSelected->G3dProc(task, param, info);
        }

        CheckCallback_CALC_VIEW(CALLBACK_TIMING_C, param, info);
        break;

    case G3DPROC_CALC_VTX:
    case G3DPROC_DRAW_OPA:
    case G3DPROC_DRAW_XLU:
    case G3DPROC_UPDATEFRAME:
    case G3DPROC_CHILD_DETACHED:
    case G3DPROC_ATTACH_PARENT:
    case G3DPROC_DETACH_PARENT:
    default:
        DefG3dProcScnGroup(task, param, info);
        break;
    }
}

} // namespace g3d
} // namespace nw4r
