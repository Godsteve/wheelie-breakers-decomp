/* The two matrix helpers of the material code in the Home Button menu's layout library.
 * They are private to the original file, so their symbol names contain the name of that file. */
#ifndef WB_HBM_MATERIAL_MTX_H
#define WB_HBM_MATERIAL_MTX_H

#include "wb/hbm_lyt.h"

namespace {
using namespace nw4hbm;
using namespace nw4hbm::lyt;

/* Builds the matrix that scales, rotates and moves the texture coordinates of a picture.
 * Rotation and scale work around the middle of the texture (0.5, 0.5), not around its corner:
 * the coordinates are moved to the centre, transformed and moved back again. */
void CalcTextureMtx(math::MTX34 *mtx, const TexSRT &transform) {
    math::VEC2 center(0.5f, 0.5f);

    f32 cosR = math::CosDeg(transform.rotate);
    f32 sinR = math::SinDeg(transform.rotate);

    /* first row: the new u */
    f32 fromU = cosR * transform.scale.x, fromV = -sinR * transform.scale.y;
    mtx->mtx[0][0] = fromU;
    mtx->mtx[0][1] = fromV;
    mtx->mtx[0][2] = 0.0f;
    mtx->mtx[0][3] = transform.translate.x + center.x + fromU * -center.x + fromV * -center.y;

    /* second row: the new v */
    fromU = sinR * transform.scale.x;
    fromV = cosR * transform.scale.y;
    mtx->mtx[1][0] = fromU;
    mtx->mtx[1][1] = fromV;
    mtx->mtx[1][2] = 0.0f;
    mtx->mtx[1][3] = transform.translate.y + center.y + fromU * -center.x + fromV * -center.y;

    /* the third row is not used by two-dimensional textures */
    mtx->mtx[2][0] = 0.0f;
    mtx->mtx[2][1] = 0.0f;
    mtx->mtx[2][2] = 1.0f;
    mtx->mtx[2][3] = 0.0f;
}

/* Hands the matrix of an indirect texture to the graphics chip. The chip stores each number as a
 * fraction below 1 and keeps one power of two for the whole matrix. So the matrix is halved or
 * doubled until its largest number lies between 0.5 and 1, which loses the least precision. */
void SetIndTexMtx(GXIndTexMtxID id, const Mtx23 mtx) {
    f32 m00, m01, m02;
    f32 m10, m11, m12;
    f32 size00, size01, size02;      /* the same numbers without their signs */
    f32 size10, size11, size12;
    s8 exponent = 0;

    m00 = mtx[0][0];
    m01 = mtx[0][1];
    m02 = mtx[0][2];
    m10 = mtx[1][0];
    m11 = mtx[1][1];
    m12 = mtx[1][2];

    size00 = math::FAbs(m00);
    size01 = math::FAbs(m01);
    size02 = math::FAbs(m02);
    size10 = math::FAbs(m10);
    size11 = math::FAbs(m11);
    size12 = math::FAbs(m12);

    if (size00 >= 1.0f || size01 >= 1.0f || size02 >= 1.0f || size10 >= 1.0f || size11 >= 1.0f || size12 >= 1.0f) {
        /* too large: halve; 46 is the largest exponent the chip knows */
        do {
            if (exponent >= 46) {
                break;
            }
            exponent++;

            m00 /= 2.0f;
            m01 /= 2.0f;
            m02 /= 2.0f;
            m10 /= 2.0f;
            m11 /= 2.0f;
            m12 /= 2.0f;

            size00 /= 2.0f;
            size01 /= 2.0f;
            size02 /= 2.0f;
            size10 /= 2.0f;
            size11 /= 2.0f;
            size12 /= 2.0f;
        } while (size00 >= 1.0f || size01 >= 1.0f || size02 >= 1.0f || size10 >= 1.0f || size11 >= 1.0f || size12 >= 1.0f);
    } else if (size00 < 0.5f && size01 < 0.5f && size02 < 0.5f && size10 < 0.5f && size11 < 0.5f && size12 < 0.5f) {
        /* too small: double; -17 is the smallest exponent */
        do {
            exponent--;

            m00 *= 2.0f;
            m01 *= 2.0f;
            m02 *= 2.0f;
            m10 *= 2.0f;
            m11 *= 2.0f;
            m12 *= 2.0f;

            size00 *= 2.0f;
            size01 *= 2.0f;
            size02 *= 2.0f;
            size10 *= 2.0f;
            size11 *= 2.0f;
            size12 *= 2.0f;
        } while (size00 < 0.5f && size01 < 0.5f && size02 < 0.5f && size10 < 0.5f && size11 < 0.5f && size12 < 0.5f && exponent > -17);
    }

    Mtx23 fractions = {{m00, m01, m02}, {m10, m11, m12}};
    GXSetIndTexMtx(id, fractions, exponent);
}
}

#endif
