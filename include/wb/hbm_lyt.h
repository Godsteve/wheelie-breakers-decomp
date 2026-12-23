/* The Home Button menu carries its own copy of the NW4R layout and font library.
 * The code is the same as in the public library, only the namespace is called nw4hbm instead of nw4r.
 * The class layouts come from the wii-ipl project (libs/ipl, CC0); this header gives them the menu's namespace.
 * A file that includes it needs the wb-flags line of its neighbours, which holds the include folders. */
#ifndef WB_HBM_LYT_H
#define WB_HBM_LYT_H

/* The library counts in long where this project uses int. The two are the same size, but the compiler
 * keeps them apart, and symbol names contain the difference. So the library gets its own two types. */
#define s32 nw_s32
#define u32 nw_u32

/* The symbol list keeps the nw4r names for functions that are the same in both copies of the library.
 * TexCoordAry (the texture coordinates of a pane) has functions under both names, so it is put
 * together from two classes here and takes the place of the one in common.h. */
#define TexCoordAry TexCoordAryUnused
#define nw4r nw4hbm
#include <nw4r/lyt/common.h>
#undef TexCoordAry
#undef nw4r

namespace nw4r {
namespace lyt {
namespace detail {
class TexCoordAry {
public:
    TexCoordAry();
    void Copy(const void *source, u8 count);

protected:
    /* 0x00 */ u8 mCap;                                  /* sets of coordinates there is memory for */
    /* 0x01 */ u8 mNum;                                  /* sets in use */
    /* 0x04 */ nw4hbm::lyt::detail::TexCoords *mpData;
};
}
}
}

namespace nw4hbm {
namespace lyt {
namespace detail {
class TexCoordAry : public nw4r::lyt::detail::TexCoordAry {
public:
    void Free();
    void Reserve(u8 count);
    void SetSize(u8 count);

    u8 GetSize() const { return mNum; }
    const TexCoords *GetArray() const { return mpData; }
    bool IsEmpty() const { return mCap == 0; }
};
}
}
}

#define nw4r nw4hbm
#include <nw4r/lyt/layout.h>
#include <nw4r/lyt/material.h>
#include <nw4r/lyt/pane.h>
#include <nw4r/lyt/picture.h>
#include <nw4r/lyt/textBox.h>
#include <nw4r/lyt/window.h>
#include <nw4r/math.h>
#include <cstring>

#endif
