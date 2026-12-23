/* lib/sdk/msl_scanf__80155DB0.c: parse_format_scanf. Belongs to lib/sdk/msl_scanf.c, kept apart because its declarations differ from its neighbours'. */
/* 80155DB0 size 0x6B4 likely: format parser of __sformatter */
#include "wb/sdk.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -str reuse,pool,readonly */
/* Settings of the MSL library; source: libs/petari/src/MSL_C/scanf.c */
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

static inline int isdigit(int c) {
    return ((c < 0) || (c >= 0x100)) ? 0 : (int)(_current_locale.ctype_cmpt_ptr->ctype_map_ptr[c] & 0x8);
}

enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    intmax_argument,
    size_t_argument,
    ptrdiff_argument,
    long_long_argument,
    double_argument,
    long_double_argument,
    wchar_argument
};

typedef unsigned char char_map[32];

typedef struct {
    unsigned char suppress_assignment;
    unsigned char field_width_specified;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    char_map char_set;
} scan_format;
#define set_char_map(map, ch) map[(unsigned char)ch >> 3] |= (1 << (ch & 7))

/* Reads one format such as %5d or %[a-z] of the scanf functions into format. Returns the text behind it. A
 * format that is not allowed gets the conversion character 0xFF. */
const char* parse_format_scanf(const char* format_string, scan_format* format) {
    const char* s = format_string;
    int c;
    int flag_found, invert;
    scan_format f = {0, 0, normal_argument, 0, 0x7FFFFFFF, {0}};

    /* %% stands for the character itself */
    if (((c = (signed char)*++s) == '%')) {
        f.conversion_char = c;
        *format = f;
        return ((const char*)s + 1);
    }
    /* * means: read the value but do not store it */
    if (c == '*') {
        f.suppress_assignment = 1;
        c = *++s;
    }

    /* largest number of characters to read; 0 is not allowed */
    if (isdigit(c)) {
        f.field_width = 0;

        do {
            f.field_width = (f.field_width * 10) + (c - '0');
            c = *++s;
        } while (isdigit(c));

        if (f.field_width == 0) {
            f.conversion_char = 0xFF;
            *format = f;
            return ((const char*)s + 1);
        }

        f.field_width_specified = 1;
    }

    flag_found = 1;

    switch (c) {
    /* size of the variable */
    case 'h':
        f.argument_options = short_argument;

        if (s[1] == 'h') {
            f.argument_options = char_argument;
            c = *++s;
        }

        break;
    case 'l':
        f.argument_options = long_argument;

        if (s[1] == 'l') {
            f.argument_options = long_long_argument;
            c = *++s;
        }

        break;
    case 'L':
        f.argument_options = long_double_argument;
        break;

    case 'j':
        f.argument_options = intmax_argument;
        break;
    case 'z':
        f.argument_options = size_t_argument;
        break;
    case 't':
        f.argument_options = ptrdiff_argument;
        break;
    default:
        flag_found = 0;
    }

    if (flag_found) {
        c = *++s;
    }

    f.conversion_char = c;

    switch (c) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
        if (f.argument_options == long_double_argument) {
            f.conversion_char = 0xFF;
            break;
        }

        break;

    case 'a':
    case 'A':
    case 'f':
    case 'F':
    case 'e':
    case 'E':
    case 'g':
    case 'G':
        if (f.argument_options == char_argument || f.argument_options == short_argument || f.argument_options == intmax_argument ||
            f.argument_options == size_t_argument || f.argument_options == ptrdiff_argument || f.argument_options == long_long_argument) {
            f.conversion_char = 0xFF;
            break;
        }

        /* for numbers with decimals, l means double */
        if (f.argument_options == long_argument) {
            f.argument_options = double_argument;
        }

        break;

    case 'p':
        f.argument_options = long_argument;
        f.conversion_char = 'x';
        break;

    case 'c':
        if (f.argument_options == long_argument) {
            f.argument_options = wchar_argument;
        } else {
            if (f.argument_options != normal_argument) {
                f.conversion_char = 0xFF;
            }
        }

        break;

    case 's':
        if (f.argument_options == long_argument) {
            f.argument_options = wchar_argument;
        } else {
            if (f.argument_options != normal_argument) {
                f.conversion_char = 0xFF;
            }
        }

        {
            int i;
            unsigned char* p;

            for (i = sizeof(f.char_set), p = f.char_set; i; --i) {
                *p++ = 0xFF;
            }

            /* %s takes everything but white space: clear the bits of the characters 9 to 13 and of the space */
            f.char_set[1] = 0xC1;
            f.char_set[4] = 0xFE;
        }

        break;

    case 'n':
        break;

    /* a set of characters: one bit for each of the 256 characters */
    case '[':
        if (f.argument_options == long_argument) {
            f.argument_options = wchar_argument;
        } else {
            if (f.argument_options != normal_argument) {
                f.conversion_char = 0xFF;
            }
        }

        c = *++s;
        invert = 0;

        /* ^ means every character that is not in the set */
        if (c == '^') {
            invert = 1;
            c = *++s;
        }

        /* a ] in the first place belongs to the set */
        if (c == ']') {
            set_char_map(f.char_set, ']');
            c = *++s;
        }

        while (c && c != ']') {
            int d;
            set_char_map(f.char_set, c);

            /* a range such as a-z */
            if (*(s + 1) == '-' && (d = *(s + 2)) != 0 && d != ']') {
                while (++c <= d) {
                    set_char_map(f.char_set, c);
                }

                c = *(s += 3);
            } else {
                c = *++s;
            }
        }

        /* the closing ] is missing */
        if (!c) {
            f.conversion_char = 0xFF;
            break;
        }

        if (invert) {
            int i;
            unsigned char* p;

            for (i = sizeof(f.char_set), p = f.char_set; i; --i, ++p) {
                *p = ~*p;
            }

            break;
        }

        break;

    default:
        f.conversion_char = 0xFF;
        break;
    }

    *format = f;
    return ((const char*)s + 1);
}
