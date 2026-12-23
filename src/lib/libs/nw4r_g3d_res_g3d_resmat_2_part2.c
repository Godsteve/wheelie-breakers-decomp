/* lib/libs/nw4r_g3d_res_g3d_resmat_2_part2.c  0x8021F008-0x8021F02C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 8021F008 size 0x24 likely: BP register 0xF3 */
#pragma push
#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#include "wb/lib_r4h.h"
using namespace nw4r::g3d;

/* writes one BP register: command byte 0x61, then the value */
namespace nw4r { namespace g3d { namespace detail {
void ResWriteBPCmd(u8 *command, unsigned long reg);
}}}

struct MaterialPixelBlock {
    /* 0x00 */ u8 alphaCompare[5];             /* BP command: 0x61, then the 32-bit register value */
};
struct ResMatPix {
    /* 0x00 */ MaterialPixelBlock *data;
};

/* Writes the alpha test into the display list of a material. It decides which pixels are drawn: two comparisons
 * (comp0 with ref0, comp1 with ref1), joined by logic. */
extern "C" void nw4r_g3d_ResMatPix_GXSetAlphaCompare(ResMatPix *self, int comp0, u8 ref0, int logic, int comp1, u8 ref1) {
    u8 *command = self->data->alphaCompare;
    /* put the settings in one value; 0xF3 is the number of the graphics register */
    u32 reg = ref0 | ref1 << 8 | comp0 << 16 | comp1 << 19 | logic << 22 | 0xF3 << 24;

    nw4r::g3d::detail::ResWriteBPCmd(command, reg);
}

#pragma cplusplus reset
#pragma pop
