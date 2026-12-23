/* lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_math_math_triangular__801DAC64.c: Atan2FIdx__Q26nw4hbm4mathFff. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_nw4hbm_math_math_triangular.c, kept apart because its declarations differ from its neighbours'. */
/* 801DAC64 size 0x1B0 likely: quadrant selection on (y,x) */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -inline auto -ipa file -Cpp_exceptions off -fp_contract off -use_lmw_stmw off -sdata 0 -sdata2 0 */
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

/* Arc tangent of i / 32, in table steps (256 steps = 360 degrees), and the step to the next entry. */
struct ArcTanSample {
    f32 value;
    f32 delta;
};

static ArcTanSample sArcTanTbl[] = {
    {0.000000000f, 1.272825360f}, {1.272825360f, 1.270345807f}, {2.543171167f, 1.265415549f},
    {3.808586597f, 1.258091569f}, {5.066678524f, 1.248457074f}, {6.315135479f, 1.236619473f},
    {7.551754951f, 1.222707152f}, {8.774461746f, 1.206866622f}, {9.981328964f, 1.189258218f},
    {11.170586586f, 1.170052886f}, {12.340640068f, 1.149428010f}, {13.490067482f, 1.127564430f},
    {14.617631912f, 1.104642272f}, {15.722274780f, 1.080838680f}, {16.803113937f, 1.056325078f},
    {17.859437943f, 1.031264901f}, {18.890703201f, 1.005812049f}, {19.896514893f, 0.980109632f},
    {20.876625061f, 0.954289079f}, {21.830913544f, 0.928469777f}, {22.759384155f, 0.902758956f},
    {23.662141800f, 0.877251565f}, {24.539394379f, 0.852030873f}, {25.391424179f, 0.827168882f},
    {26.218593597f, 0.802726984f}, {27.021320343f, 0.778756559f}, {27.800077438f, 0.755300105f},
    {28.555377960f, 0.732391477f}, {29.287769318f, 0.710057378f}, {29.997825623f, 0.688317478f},
    {30.686143875f, 0.667185664f}, {31.353328705f, 0.646670520f}, {32.000000000f, 0.626776159f},
};

/* Arc tangent of a slope between 0 and 1. */
static f32 AtanOfSlope(f32 slope) {
    slope *= 32.0f;

    u16 whole = F32ToU16(slope);
    f32 rest = slope - U16ToF32(whole);

    f32 angle = sArcTanTbl[whole].value + rest * sArcTanTbl[whole].delta;
    return angle;
}

/* The next two functions are not used below. They belong to the same library file, and all number
   constants of a file share one block, so their constants decide where the others end up. */

/* Wraps an angle into the range a 16-bit number can hold; sine and cosine start with this. */
f32 WrapAngle(f32 angle) {
    while (angle >= 65536.0f) {
        angle -= 65536.0f;
    }
    return angle;
}

/* Arc tangent of any slope: slopes above 1 are measured from the vertical axis. */
f32 AtanFIdx(f32 slope) {
    if (slope >= 0.0f) {
        return slope > 1.0f ? 64.0f - AtanOfSlope(1.0f / slope) : AtanOfSlope(slope);
    }
    return slope < -1.0f ? AtanOfSlope(-1.0f / slope) + -64.0f : -AtanOfSlope(-slope);
}

/* Direction of the point (x, y), in table steps from -128 to 128.
   The table only covers slopes up to 1. So the larger of |x| and |y| always goes below the
   fraction, and the result is added to or taken from the nearest axis (0, 64, 128, -64, -128). */
f32 Atan2FIdx(f32 y, f32 x) {
    f32 longSide;
    f32 shortSide;
    f32 axis;
    bool subtract;

    if (x == 0.0f && y == 0.0f) {
        return 0.0f;
    }

    if (x >= 0.0f) {
        if (y >= 0.0f) {
            if (x >= y) {
                longSide = x;
                shortSide = y;
                axis = 0.0f;
                subtract = false;
            } else {
                longSide = y;
                shortSide = x;
                axis = 64.0f;
                subtract = true;
            }
        } else {
            if (x >= -y) {
                longSide = x;
                shortSide = -y;
                axis = 0.0f;
                subtract = true;
            } else {
                longSide = -y;
                shortSide = x;
                axis = -64.0f;
                subtract = false;
            }
        }
    } else {
        if (y >= 0.0f) {
            if (-x >= y) {
                longSide = -x;
                shortSide = y;
                axis = 128.0f;
                subtract = true;
            } else {
                longSide = y;
                shortSide = -x;
                axis = 64.0f;
                subtract = false;
            }
        } else {
            if (-x >= -y) {
                longSide = -x;
                shortSide = -y;
                axis = -128.0f;
                subtract = false;
            } else {
                longSide = -y;
                shortSide = -x;
                axis = -64.0f;
                subtract = true;
            }
        }
    }

    return subtract ? axis - AtanOfSlope(shortSide / longSide) : axis + AtanOfSlope(shortSide / longSide);
}
} // namespace math
} // namespace nw4hbm
