/* lib/sdk/rvl_mtx_mtx_3__8013379C.c: C_MTXLightFrustum. Belongs to lib/sdk/rvl_mtx_mtx_3.c, kept apart because its declarations differ from its neighbours'. */
/* 8013379C size 0xA4 proven: order in mtx.c */
#include "wb/sdk.h"

/* wb-flags: -ipa file -fp_contract off -inline auto */
/* Builds the texture matrix of a projector light whose view volume is given by its four edges
   and the distance of the near plane. It works like a perspective projection, but the result is
   scaled and moved so that it lands in texture coordinates instead of on the screen. */
void C_MTXLightFrustum(f32 m[3][4], f32 top, f32 bottom, f32 left, f32 right, f32 nearDist,
                       f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 factor = 1.0f / (right - left);

    m[0][0] = scaleS * (2.0f * nearDist * factor);
    m[0][1] = 0.0f;
    m[0][2] = scaleS * (factor * (right + left)) - transS;
    m[0][3] = 0.0f;

    factor = 1.0f / (top - bottom);
    m[1][0] = 0.0f;
    m[1][1] = scaleT * (2.0f * nearDist * factor);
    m[1][2] = scaleT * (factor * (top + bottom)) - transT;
    m[1][3] = 0.0f;

    /* the third row hands over -z, the value the hardware divides s and t by */
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}
