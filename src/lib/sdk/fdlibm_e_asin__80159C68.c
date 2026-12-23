/* lib/sdk/fdlibm_e_asin__80159C68.c: __ieee754_asin. Belongs to lib/sdk/fdlibm_e_asin.c, kept apart because its declarations differ from its neighbours'. */
/* 80159C68 size 0x298 proven: called by asin */
#include "wb/sdk.h"

f64 asin(void);
/* wb-cc: GC/3.0a5 */
#pragma fp_contract off

extern double sqrt(double);
extern int __float_nan[];
static const double
one = 1.00000000000000000000e+00,
big = 1.000e+300,
pio2_hi = 1.57079632679489655800e+00,
pio2_lo = 6.12323399573676603587e-17,
pio4_hi = 7.85398163397448278999e-01,
pS0 = 1.66666666666666657415e-01,
pS1 = -3.25565818622400915405e-01,
pS2 = 2.01212532134862925881e-01,
pS3 = -4.00555345006794114027e-02,
pS4 = 7.91534994289814532176e-04,
pS5 = 3.47933107596021167570e-05,
qS1 = -2.40339491173441421878e+00,
qS2 = 2.02094576023350569471e+00,
qS3 = -6.88283971605453293030e-01,
qS4 = 7.70381505559019352791e-02;

/* Arc sine of x. ix is the upper half of x as bits without the sign, which makes the comparisons fast. A value
 * outside -1 to 1 gives "not a number". */
double __ieee754_asin(double x)
{
    double t,w,p,q,c,r,s;
    int hx,ix;
    hx = *(int*)&x ;
    ix = hx&0x7fffffff;
    /* x is 1 or more in size; exactly 1 gives pi/2 */
    if(ix>= 0x3ff00000) {
        if(((ix-0x3ff00000)|*(1 + (int*)&x) )==0)
        return x*pio2_hi+x*pio2_lo;
        return (*(float*)__float_nan) ;
    /* below 0.5: a quotient of two polynomials */
    } else if (ix<0x3fe00000) {
        /* below 2^-27: asin(x) is x */
        if(ix<0x3e400000) {
            if(big+x>one) return x;
        } else
        t = x*x;
        p = t*(pS0+t*(pS1+t*(pS2+t*(pS3+t*(pS4+t*pS5)))));
        q = one+t*(qS1+t*(qS2+t*(qS3+t*qS4)));
        w = p/q;
        return x+x*w;
    }
    /* 0.5 to 1: use asin(x) = pi/2 - 2 * asin(sqrt((1 - x) / 2)) */
    w = one-__fabs(x);
    t = w*0.5;
    p = t*(pS0+t*(pS1+t*(pS2+t*(pS3+t*(pS4+t*pS5)))));
    q = one+t*(qS1+t*(qS2+t*(qS3+t*qS4)));
    s = sqrt(t);
    /* above 0.975 the simple formula is exact enough */
    if(ix>=0x3FEF3333) {
        w = p/q;
        t = pio2_hi-(2.0*(s+s*w)-pio2_lo);
    } else {
        w = s;
        /* split the root into an exact upper part and a small rest */
        *(1 + (int*)&w) = 0;
        c = (t-w*w)/(s+w);
        r = p/q;
        p = 2.0*s*r-(pio2_lo-2.0*c);
        q = pio4_hi-2.0*w;
        t = pio4_hi-(p-q);
    }
    if(hx>0) return t; else return -t;
}
