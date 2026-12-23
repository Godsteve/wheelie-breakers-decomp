/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_math_math_triangular__801DAB90.c: SinFIdx__Q26nw4hbm4mathFf. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_math_math_triangular.c, kept apart because its declarations differ from its neighbours'. */
/* 801DAB90 size 0x74 likely: table lookup, sign flip for negative input */
#include "wb/libs.h"

f64 sin(f64 farg0);
/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
/* One entry of the sine table: 256 entries make a full circle.
   The deltas are the steps to the next entry, so values in between can be interpolated. */
struct SinCosSample {
    f32 sinValue;
    f32 cosValue;
    f32 sinDelta;
    f32 cosDelta;
};

extern "C" const SinCosSample nw4hbm_math_sSinCosTbl[];

namespace nw4hbm {
namespace math {
/* These three helpers are single machine instructions in the library's own headers
   (libs/ogws/include/nw4r/math/math_arithmetic.h and revolution/OS/OSFastCast.h):
   the C language has no way to ask for them. */
static inline f32 FAbs(register f32 x) {
    register f32 result;
    asm { fabs result, x }
    return result;
}

/* Fast conversions through the quantized store and load: register 3 is set up for unsigned 16-bit values.
   The store writes only two bytes, which are then read back as a u16. */
static inline u16 F32ToU16(register f32 value) {
    f32 buffer;
    register f32* out = &buffer;
    asm { psq_st value, 0(out), 1, 3 }
    return *(u16*)out;
}

static inline f32 LoadU16(register const u16* in) {
    register f32 result;
    asm { psq_l result, 0(in), 1, 3 }
    return result;
}

static inline f32 U16ToF32(u16 value) {
    return LoadU16(&value);
}

/* Sine of an angle given in table steps (256 steps = 360 degrees). */
f32 SinFIdx(f32 fidx) {
    f32 angle = FAbs(fidx);

    /* keep the angle in the range a 16-bit number can hold */
    while (angle >= 65536.0f) {
        angle -= 65536.0f;
    }

    /* whole part: table entry; rest: how far we are on the way to the next entry */
    u16 whole = F32ToU16(angle);
    f32 rest = angle - U16ToF32(whole);

    f32 sin = nw4hbm_math_sSinCosTbl[whole & 0xFF].sinValue + rest * nw4hbm_math_sSinCosTbl[whole & 0xFF].sinDelta;

    /* sin(-x) = -sin(x) */
    return fidx < 0.0f ? -sin : sin;
}
} // namespace math
} // namespace nw4hbm
