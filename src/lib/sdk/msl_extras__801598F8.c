/* lib/sdk/msl_extras__801598F8.c: stricmp. Belongs to lib/sdk/msl_extras.c, kept apart because its declarations differ from its neighbours'. */
/* 801598F8 size 0xA8 proven: compare without case */
#include "wb/sdk.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -str reuse,pool,readonly */
/* Settings of the MSL library; source: libs/petari/src/MSL_C/extras.c */
typedef unsigned short wchar_t;
typedef unsigned long size_t;

/* the parts of <locale.h> and <ctype.h> that this file uses */
struct _loc_ctype_cmpt {
    char name[8];
    const unsigned short *ctype_map_ptr;
    const unsigned char *upper_map_ptr;
    const unsigned char *lower_map_ptr;
};

struct __locale {
    struct __locale *next_locale;
    char name[0x30];
    struct _loc_coll_cmpt *coll_cmpt_ptr;
    struct _loc_ctype_cmpt *ctype_cmpt_ptr;
};

extern struct __locale _current_locale;

static inline int tolower(int c) {
    return ((c < 0) || (c >= 0x100)) ? c : (int) (_current_locale.ctype_cmpt_ptr->lower_map_ptr[c]);
}

/* Compares two texts without looking at upper and lower case. Returns -1, 0 or 1. */
int stricmp(const char *s1, const char *s2) {
    char c1, c2;

    while (1) {
        c1 = tolower(*s1++);
        c2 = tolower(*s2++);

        if (c1 < c2) {
            return -1;
        }

        if (c1 > c2) {
            return 1;
        }

        if (c1 == 0) {
            return 0;
        }
    }
}
