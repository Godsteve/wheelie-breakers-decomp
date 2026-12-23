/* lib/libs/nw4r_g3d_g3d_scnlod__80240370.c: Switch__Q34nw4r3g3d6ScnLODFUl. Belongs to lib/libs/nw4r_g3d_g3d_scnlod.c, kept apart because its declarations differ from its neighbours'. */
/* 80240370 size 0xB4 likely: calls +0xE8 and picks a child */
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

/* Chooses the child to show. The view calculation comes before drawing, and its choice has to stay the same for the
 * drawing after it; so a call from the other side only takes the note away, and the choice is made anew next time. */
void ScnLOD::Switch(u32 reason) {
    if (mSelectedBy == 0 || mSelectedBy == reason) {
        if (static_cast<int>(Size()) > 0) {
            int index = mFunc != NULL ? mFunc(this) : 0;

            if (index >= 0) {
                mSelected = (*this)[index];
            } else {
                mSelected = NULL;
            }
        } else {
            mSelected = NULL;
        }

        mSelectedBy = reason;
    } else {
        mSelectedBy = 0;
    }
}

} // namespace g3d
} // namespace nw4r
