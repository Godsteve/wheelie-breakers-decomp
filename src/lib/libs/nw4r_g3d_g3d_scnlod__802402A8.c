/* lib/libs/nw4r_g3d_g3d_scnlod__802402A8.c: Construct__Q34nw4r3g3d6ScnLODFP12MEMAllocatorPUlUlPFPQ34nw4r3g3d6ScnLOD_i. Belongs to lib/libs/nw4r_g3d_g3d_scnlod.c, kept apart because its declarations differ from its neighbours'. */
/* 802402A8 size 0xC0 likely: vtable 802A4280, RTTI type string ScnLOD */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -DREVOLUTION -DNDEBUG -DNW4R_BIG_ENDIAN -DNW4R_PRODUCT -DRP_PRODUCT -DNW4R_VERSION=20070608 -DBUILD_VERSION=1 -DVERSION_RSPE01_01 -i . -i include/wb/nw4r_game -i libs/ogws/include -i libs/ogws/include/MSL -i libs/ogws/include/MSL/internal -i libs/ogws/include/nw4r */
#include "wb/ogws_g3d.h"

extern "C" {
extern const void* const nw4r_g3d_ScnLOD_vtable[];
void __ct__Q34nw4r3g3d8ScnGroupFP12MEMAllocatorPPQ34nw4r3g3d6ScnObjUl(void* self, MEMAllocator* allocator,
                                                                      nw4r::g3d::ScnObj** children, unsigned long capacity);
}

namespace nw4r {
namespace g3d {

/* A group that only shows one of its children at a time. A function of the game picks the child, usually by the
 * distance to the camera: near objects get the detailed model, far ones a simple one ("level of detail"). */
class ScnLOD : public ScnGroup {
public:
    /* returns the number of the child to show, or a negative number for none */
    typedef int (*LODFunc)(ScnLOD* lod);

    static ScnLOD* Construct(MEMAllocator* allocator, library_u32* size, library_u32 maxNumChildren, LODFunc func);

    /* The constructor, as a function on raw memory: the table of virtual functions is shared with the other files. */
    static ScnLOD* Init(void* buffer, MEMAllocator* allocator, ScnObj** children, u32 maxNumChildren, LODFunc func) {
        ScnLOD* lod = static_cast<ScnLOD*>(buffer);
        if (lod != NULL) {
            __ct__Q34nw4r3g3d8ScnGroupFP12MEMAllocatorPPQ34nw4r3g3d6ScnObjUl(lod, allocator, children, maxNumChildren);
            *reinterpret_cast<const void* const**>(lod) = nw4r_g3d_ScnLOD_vtable;
            lod->mFunc = func;
            lod->mSelected = NULL;
            lod->mSelectedBy = 0;
        }
        return lod;
    }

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

/* Creates the group. The list of children stands directly behind the object. With size the caller gets the number of
 * bytes that are needed; without an allocator nothing is created, so the size can be asked for beforehand. */
ScnLOD* ScnLOD::Construct(MEMAllocator* allocator, u32* size, u32 maxNumChildren, LODFunc func) {
    ScnLOD* lod = NULL;
    u32 childrenSize = maxNumChildren * sizeof(ScnObj*);
    u32 needed = align4(sizeof(ScnLOD) + childrenSize);

    if (size != NULL) {
        *size = needed;
    }

    if (allocator != NULL) {
        u8* buffer = reinterpret_cast<u8*>(Alloc(allocator, needed));
        if (buffer == NULL) {
            return NULL;
        }

        lod = ScnLOD::Init(buffer, allocator, reinterpret_cast<ScnObj**>(buffer + sizeof(ScnLOD)), maxNumChildren, func);
    }

    return lod;
}

} // namespace g3d
} // namespace nw4r
