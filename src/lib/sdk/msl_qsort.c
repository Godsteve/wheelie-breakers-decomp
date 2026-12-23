/* lib/sdk/msl_qsort.c  0x80155C18-0x80155D88. File name and borders are suggestions; see docs/regions/sdk.md. */
#include "wb/sdk.h"


/* 80155C18 size 0x170 proven: heap sort with compare callback */
typedef int (*QsortCompare)(const void *a, const void *b);

#define TABLE_PTR(i) (((char *)table) + (size * ((i) - 1)))

#define SWAP(dst, src, cnt)                                                    \
    do {                                                                       \
        char *p;                                                               \
        char *q;                                                               \
        u32 n = cnt;                                                           \
        u32 tmp;                                                               \
        for (p = (char *)src - 1, q = (char *)dst - 1, n++; --n;) {            \
            tmp = *++q;                                                        \
            *q = *++p;                                                         \
            *p = tmp;                                                          \
        }                                                                      \
    } while (0)

/* heap sort */
void qsort(void *table, u32 count, u32 size, QsortCompare compare) {
    u32 l, r, j;
    char *lp, *rp, *ip, *jp, *kp;

    if (count < 2) {
        return;
    }
    r = count;
    l = (r / 2) + 1;
    lp = TABLE_PTR(l);
    rp = TABLE_PTR(r);
    for (;;) {
        if (l > 1) {
            l--;
            lp -= size;
        } else {
            SWAP(lp, rp, size);
            if (--r == 1) {
                return;
            }
            rp -= size;
        }
        j = l;
        jp = TABLE_PTR(j);
        while (j * 2 <= r) {
            j *= 2;
            ip = jp;
            jp = TABLE_PTR(j);
            if (j < r) {
                kp = jp + size;
                if (compare(jp, kp) < 0) {
                    jp = kp;
                    j++;
                }
            }
            if (compare(ip, jp) < 0) {
                SWAP(ip, jp, size);
            } else {
                break;
            }
        }
    }
}
