/* lib/sdk/fdlibm_k_tan__8015CD24.c: __kernel_tan. Belongs to lib/sdk/fdlibm_k_tan.c, kept apart because its declarations differ from its neighbours'. */
/* 8015CD24 size 0x258 proven: used by tan */
#include "wb/sdk.h"

f64 tan(f64 farg0);
/* wb-cc: GC/3.0a5 */
#pragma fp_contract off

const static double T[] = {
3.33333333333334091986e-01, 1.33333333333201242699e-01, 5.39682539762260521377e-02, 2.18694882948595424599e-02, 8.86323982359930005737e-03,
3.59207910759131235356e-03, 1.45620945432529025516e-03, 5.88041240820264096874e-04, 2.46463134818469906812e-04, 7.81794442939557092300e-05,
7.14072491382608190305e-05, -1.85586374855275456654e-05, 2.59073051863633712884e-05,
};

/* Tangent of x for |x| up to pi/4; y holds the lost digits of x. iy = 1 gives tan(x), iy = -1 gives -1/tan(x). */
double __kernel_tan(double x, double y, int iy) {
    double z, r, v, w, s;
    int ix, hx;

    hx = *(int*)&x;
    ix = hx & 0x7fffffff;

    /* below 2^-28: tan(x) is x */
    if (ix < 0x3e300000) {
        if ((int)x == 0) {
            if (((ix | *(1 + (int*)&x)) | (iy + 1)) == 0) {
                return 1.00000000000000000000e+00 / __fabs(x);
            } else {
                return (iy == 1) ? x : -1.00000000000000000000e+00 / x;
            }
        }
    }

    /* above 0.674: calculate with pi/4 - x instead */
    if (ix >= 0x3FE59428) {
        if (hx < 0) {
            x = -x;
            y = -y;
        }

        z = 7.85398163397448278999e-01 - x;
        w = 3.06161699786838301793e-17 - y;
        x = z + w;
        y = 0.0;
    }

    z = x * x;
    w = z * z;
    /* polynomial in x, odd and even parts apart */
    r = T[1] + w * (T[3] + w * (T[5] + w * (T[7] + w * (T[9] + w * T[11]))));
    v = z * (T[2] + w * (T[4] + w * (T[6] + w * (T[8] + w * (T[10] + w * T[12])))));
    s = z * x;
    r = y + z * (s * (r + v) + y);
    r += T[0] * s;
    w = x + r;

    if (ix >= 0x3FE59428) {
        /* turn the result for pi/4 - x back */
        v = (double)iy;
        return (1 - ((hx >> 30) & 2)) * (v - 2.0 * (x - (w * w / (w + v) - r)));
    }

    if (iy == 1) {
        return w;
    } else {
        /* -1/tan(x), calculated in two parts for more digits */
        double a, t;
        z = w;
        *(1 + (int*)&z) = 0;
        v = r - (z - x);
        t = a = -1.0 / w;
        *(1 + (int*)&t) = 0;
        s = 1.0 + t * z;
        return t + a * (s + t * v);
    }
}
