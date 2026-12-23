/* lib/sdk/fdlibm_e_pow__8015A868.c: __ieee754_pow. Belongs to lib/sdk/fdlibm_e_pow.c, kept apart because its declarations differ from its neighbours'. */
/* 8015A868 size 0x848 proven: sqrt and scalbn */
#include "wb/sdk.h"

/* wb-cc: GC/3.0a5 */
#pragma fp_contract off

extern int errno;
double sqrt(double);
double scalbn(double, int);
extern int __float_nan[];
static const double
bp[] = {1.0, 1.5,},
dp_h[] = { 0.0, 5.84962487220764160156e-01,},
dp_l[] = { 0.0, 1.35003920212974897128e-08,},
zero = 0.0,
one = 1.0,
two = 2.0,
two53 = 9007199254740992.0,
big = 1.0e300,
tiny = 1.0e-300,
L1 = 5.99999999999994648725e-01,
L2 = 4.28571428578550184252e-01,
L3 = 3.33333329818377432918e-01,
L4 = 2.72728123808534006489e-01,
L5 = 2.30660745775561754067e-01,
L6 = 2.06975017800338417784e-01,
P1 = 1.66666666666666019037e-01,
P2 = -2.77777777770155933842e-03,
P3 = 6.61375632143793436117e-05,
P4 = -1.65339022054652515390e-06,
P5 = 4.13813679705723846039e-08,
lg2 = 6.93147180559945286227e-01,
lg2_h = 6.93147182464599609375e-01,
lg2_l = -1.90465429995776804525e-09,
ovt = 8.0085662595372944372e-0017,
cp = 9.61796693925975554329e-01,
cp_h = 9.61796700954437255859e-01,
cp_l = -7.02846165095275826516e-09,
ivln2 = 1.44269504088896338700e+00,
ivln2_h = 1.44269502162933349609e+00,
ivln2_l = 1.92596299112661746887e-08;

/* x to the power of y. It calculates 2^(y * log2(x)), with every important value split into an upper and a
 * lower part for more digits. hx, ix, hy and iy are the upper halves of x and y as bits. */
double __ieee754_pow(double x, double y) {
    double z, ax, z_h, z_l, p_h, p_l;
    double y1, t1, t2, r, s, t, u, v, w;
    int i, j, k, yisint, n;
    int hx, hy, ix, iy;
    unsigned int lx, ly;
    hx = (*(int*)&x);
    lx = *(1 + (int*)&x);
    hy = (*(int*)&y);
    ly = *(1 + (int*)&y);
    ix = hx & 0x7FFFFFFF;
    iy = hy & 0x7FFFFFFF;
    /* anything to the power of 0 is 1 */
    if ((iy | ly) == 0) {
        return one;
    }
    /* one of them is not a number (the line after the return is never reached) */
    if (ix > 0x7FF00000 || ((ix == 0x7FF00000) && (lx != 0)) || iy > 0x7FF00000 || ((iy == 0x7FF00000) && (ly != 0))) {
        return x + y;
        /* error number for "outside the allowed range" */
        errno = 0x21;
    }
    /* for a negative x: 0 when y is no whole number, 1 when it is odd, 2 when it is even */
    yisint = 0;
    if (hx < 0) {
        if (iy >= 0x43400000) {
            yisint = 2;
        }
        else if (iy >= 0x3FF00000) {
            k = (iy >> 20) - 0x3FF;
            if (k > 20) {
                j = ly >> (52 - k);
                if ((j << (52 - k)) == ly) {
                    yisint = 2 - (j & 1);
                }
            }
            else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) {
                    yisint = 2 - (j & 1);
                }
            }
        }
    }
    if (ly == 0) {
        /* y is infinite */
        if (iy == 0x7FF00000) {
            if (((ix - 0x3FF00000) | lx) == 0) {
                return y - y;
            }
            else if (ix >= 0x3FF00000) {
                return (hy >= 0) ? y : zero;
            }
            else {
                return (hy < 0) ? -y : zero;
            }
        }
        /* y is 1 or -1 */
        if (iy == 0x3FF00000) {
            if (hy < 0) {
                return one / x;
            }
            return x;
        }
        /* y is 2 */
        if (hy == 0x40000000) {
            return x * x;
        }
        /* y is 0.5 */
        if (hy == 0x3FE00000) {
            if(hx >= 0) {
                return sqrt(x);
            }
        }
    }
    ax = __fabs(x);
    if (lx == 0) {
        /* x is infinite, 0, 1 or -1 */
        if (ix == 0x7FF00000 || ix == 0 || ix == 0x3FF00000) {
            z = ax;
            if (hy < 0) {
                z = one / z;
            }
            if (hx < 0) {
                if (((ix - 0x3FF00000) | yisint) == 0) {
                    z = (z - z) / (z - z);
                }
                else if (yisint == 1) {
                    z = -z;
                }
            }
            return z;
        }
    }
    /* a negative x needs a whole number y */
    if ((((hx >> 31) + 1) | yisint) == 0) {
        errno = 0x21;
        return (*(float*)__float_nan) ;
    }
    /* y is larger than 2^31: the result is almost always 0 or infinite */
    if (iy > 0x41E00000) {
        if (iy > 0x43F00000) {
            if (ix <= 0x3FEFFFFF) {
                return (hy < 0) ? big * big : tiny * tiny;
            }
            if (ix >= 0x3FF00000) {
                return (hy > 0) ? big * big : tiny * tiny;
            }
        }
        if (ix < 0x3FEFFFFF) {
            return (hy < 0) ? big * big : tiny * tiny;
        }
        if (ix > 0x3FF00000) {
            return (hy > 0) ? big * big : tiny * tiny;
        }
        /* x is very near 1: log2 from a short series */
        t = x - 1;
        w = (t * t) * (0.5 - t * (0.3333333333333333333333 - t * 0.25));
        u = ivln2_h * t;
        v = t * ivln2_l - w * ivln2;
        t1 = u + v;
        *(1 + (int*)&t1) = 0;
        t2 = v - (t1 - u);
    } else {
        double s2, s_h, s_l, t_h, t_l;
        n = 0;
        /* very small x: make it larger first */
        if (ix < 0x100000) {
            ax *= two53;
            n -= 53;
            ix = (*(int*)&ax);
        }
        n += ((ix) >> 20) - 0x3FF;
        j = ix & 0xFFFFF;
        ix = j | 0x3FF00000;
        /* bring x near 1 or 1.5; k tells which one */
        if (j <= 0x3988E) {
            k = 0;
        }
        else if (j < 0xBB67A) {
            k = 1;
        }
        else {
            k = 0;
            n += 1;
            ix -= 0x100000;
        }
        (*(int*)&ax) = ix;
        u = ax - bp[k];
        v = one / (ax + bp[k]);
        s = u * v;
        s_h = s;
        *(1 + (int*)&s_h) = 0;
        t_h = zero;
        (*(int*)&t_h)=((ix >> 1) | 0x20000000) + 0x80000 + (k << 18);
        t_l = ax - (t_h - bp[k]);
        s_l = v * ((u - s_h * t_h) - s_h * t_l);
        s2 = s * s;
        r = s2 * s2 * (L1 + s2 * (L2 + s2 * (L3 + s2 * (L4 + s2 * (L5 + s2 * L6)))));
        r += s_l * (s_h + s);
        s2 = s_h * s_h;
        /* log2(x) = t1 + t2 */
        t_h = 3.0 + s2 + r;
        *(1 + (int*)&t_h) = 0;
        t_l = r-((t_h-3.0)-s2);
        u = s_h * t_h;
        v = s_l * t_h + t_l * s;
        p_h = u + v;
        *(1 + (int*)&p_h) = 0;
        p_l = v - (p_h - u);
        z_h = cp_h * p_h;
        z_l = cp_l * p_h + p_l * cp + dp_l[k];
        t = n;
        t1 = (((z_h + z_l) + dp_h[k]) + t);
        *(1 + (int*)&t1) = 0;
        t2 = z_l - (((t1 - t) - dp_h[k]) - z_h);
    }
    /* sign of the result */
    s = one;
    if ((((hx >> 31) + 1) | (yisint - 1)) == 0) {
        s = -one;
    }
    y1 = y;
    *(1 + (int*)&y1) = 0;
    /* y * log2(x) = p_h + p_l */
    p_l = (y - y1) * t1 + y * t2;
    p_h = y1 * t1;
    z = p_l + p_h;
    j = (*(int*)&z);
    i = *(1 + (int*)&z);
    /* 1024 or more: too large */
    if (j >= 0x40900000) {
        if (((j - 0x40900000) | i) != 0) {
            return s * big * big;
        }
        else {
            if (p_l + ovt > z - p_h) {
                return s * big * big;
            }
        }
    }
    /* -1075 or less: too small */
    else if ((j & 0x7FFFFFFF) >= 0x4090CC00) {
        if (((j - 0xC090CC00) | i) != 0) {
            return s * tiny * tiny;
        }
        else {
            if (p_l <= z - p_h) {
                return s * tiny * tiny;
            }
        }
    }
    i = j & 0x7FFFFFFF;
    k = (i >> 20) - 0x3FF;
    n = 0;
    /* split off the whole part n; 2^n is put into the exponent at the end */
    if (i > 0x3FE00000) {
        n = j + (0x100000 >> (k + 1));
        k = ((n & 0x7FFFFFFF) >> 20) - 0x3FF;
        t = zero;
        (*(int*)&t) = (n & ~(0xFFFFF >> k));
        n = ((n & 0xFFFFF) | 0x100000) >> (20 - k);
        if (j < 0) {
            n = -n;
        }
        p_h -= t;
    }
    t = p_l + p_h;
    *(1 + (int*)&t) = 0;
    u = t * lg2_h;
    v = (p_l - (t - p_h)) * lg2 + t * lg2_l;
    z = u + v;
    w = v - (z - u);
    t = z * z;
    t1 = z - t * (P1 + t * (P2 + t * (P3 + t * (P4 + t * P5))));
    r = (z * t1) / (t1 - two) - (w + z * w);
    z = one - (r - z);
    j = (*(int*)&z);
    j += (n << 20);
    /* a very small result needs scalbn */
    if ((j >> 20) <= 0) {
        z = scalbn(z, n);
    }
    else {
        (*(int*)&z) += (n << 20);
    }
    return s * z;
}
