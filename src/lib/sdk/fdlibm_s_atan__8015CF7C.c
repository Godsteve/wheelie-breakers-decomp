/* lib/sdk/fdlibm_s_atan__8015CF7C.c: atan. Belongs to lib/sdk/fdlibm_s_atan.c, kept apart because its declarations differ from its neighbours'. */
/* 8015CF7C size 0x240 proven: used by atan2 */
#include "wb/sdk.h"

/* wb-cc: GC/3.0a5 */
#pragma fp_contract off

const static double atanhi[] = {4.63647609000806093515e-01, 7.85398163397448278999e-01, 9.82793723247329054082e-01, 1.57079632679489655800e+00};
const static double atanlo[] = {
2.26987774529616870924e-17,
3.06161699786838301793e-17,
1.39033110312309984516e-17,
6.12323399573676603587e-17,
};
const static double aT[] = {
3.33333333333329318027e-01, -1.99999999998764832476e-01, 1.42857142725034663711e-01, -1.11111104054623557880e-01,
9.09088713343650656196e-02, -7.69187620504482999495e-02, 6.66107313738753120669e-02, -5.83357013379057348645e-02,
4.97687799461593236017e-02, -3.65315727442169155270e-02, 1.62858201153657823623e-02,
};

/* Arc tangent of x. ix is the upper half of |x| as bits. x is first brought near 0 with one of four known
 * angles, then a polynomial is used. */
double atan(double x) {
    double w, s1, s2, z;
    int ix, hx, id;

    hx = *(int*)&x;
    ix = hx & 0x7FFFFFFF;

    /* 2^66 or more: the answer is plus or minus pi/2; "not a number" stays as it is */
    if (ix >= 0x44100000) {
        if (ix > 0x7FF00000 || (ix == 0x7FF00000 && (*(1 + (int*)&x) != 0))) {
            return x + x;
        }

        if (hx > 0) {
            return atanhi[3] + atanlo[3];
        }

        return -atanhi[3] - atanlo[3];
    }

    /* below 0.4375: no known angle needed; below 2^-29 atan(x) is x */
    if (ix < 0x3FDC0000) {
        if (ix < 0x3E200000) {
            if (1.0e300 + x > 1.0) {
                return x;
            }
        }

        id = -1;
    } else {
        x = __fabs(x);

        if (ix < 0x3FF30000) {
            if (ix < 0x3FE60000) {
                /* known angle atan(0.5) */
                id = 0;
                x = (2.0 * x - 1.0) / (2.0 + x);
            } else {
                /* known angle pi/4 */
                id = 1;
                x = (x - 1.0) / (x + 1.0);
            }
        } else {
            if (ix < 0x40038000) {
                /* known angle atan(1.5) */
                id = 2;
                x = (x - 1.5) / (1.0 + 1.5 * x);
            } else {
                /* known angle pi/2 */
                id = 3;
                x = -1.0 / x;
            }
        }
    }

    z = x * x;
    w = z * z;
    s1 = z * (aT[0] + w * (aT[2] + w * (aT[4] + w * (aT[6] + w * (aT[8] + w * aT[10])))));
    s2 = w * (aT[1] + w * (aT[3] + w * (aT[5] + w * (aT[7] + w * aT[9]))));

    if (id < 0) {
        return x - x * (s1 + s2);
    }

    /* add the known angle */
    z = atanhi[id] - ((x * (s1 + s2) - atanlo[id]) - x);
    return (hx < 0) ? -z : z;
}
