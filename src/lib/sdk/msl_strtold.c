/* lib/sdk/msl_strtold.c  0x80158C58-0x80158CDC. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 80158C58 size 0x84 likely: string to double with range error; atof has the same form */
typedef struct InStrCtrl {
    /* 0x0 */ const char *next;
    /* 0x4 */ s32 atEnd;
} InStrCtrl;
extern s32 errno;
s32 __StringRead(void *ctrl, s32 c, s32 action);
double __strtold(s32 maxWidth, s32 (*read)(void *, s32, s32), void *ctrl, s32 *charsScanned, s32 *overflow);
#define ERANGE 34
#define DBL_MIN 2.2250738585072014e-308
#define DBL_MAX 1.7976931348623157e+308

/* strtod with the end pointer left out */
double atof(const char *str) {
    double value;
    double magnitude;
    InStrCtrl ctrl;
    s32 overflow;
    s32 count;

    ctrl.next = str;
    ctrl.atEnd = 0;
    value = __strtold(0x7FFFFFFF, __StringRead, &ctrl, &count, &overflow);
    magnitude = __fabs(value);
    if (overflow || (value != 0.0 && (magnitude < DBL_MIN || magnitude > DBL_MAX))) {
        errno = ERANGE;
    }
    return value;
}
