/* lib/sdk/msl_strtoul__8015910C.c: __strtoull. Belongs to lib/sdk/msl_strtoul.c, kept apart because its declarations differ from its neighbours'. */
/* 8015910C size 0x4C4 proven: 64 bit integer parser */
#include "wb/sdk.h"

/* wb-cc: GC/3.0a5 */
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#define final_state(scan_state)	(scan_state & (0x20 | 0x40))
#define success(scan_state) (scan_state & (0x4 | 0x10 | 0x20))
#define fetch() (count++, (*ReadProc)(ReadProcArg, 0, __GetAChar))
#define unfetch(c) (*ReadProc)(ReadProcArg, c, __UngetAChar)

typedef unsigned long size_t;
typedef unsigned short wchar_t;
enum __ReadProcActions {
__GetAChar,
__UngetAChar,
__TestForError
};
typedef int (*__decode_mbyte)(wchar_t*, const char*, size_t );
typedef int (*__encode_mbyte)(char*, wchar_t);
struct _loc_ctype_cmpt {
char name[8];
const unsigned short* ctype_map_ptr;
const unsigned char* upper_map_ptr;
const unsigned char* lower_map_ptr;
const unsigned short* wctype_map_ptr;
const wchar_t* wupper_map_ptr;
const wchar_t* wlower_map_ptr;
__decode_mbyte decode_mb;
__encode_mbyte encode_wc;
};
struct __locale {
struct __locale* next_locale;
char name[0x30];
struct _loc_coll_cmpt* coll_cmpt_ptr;
struct _loc_ctype_cmpt* ctype_cmpt_ptr;
struct _loc_mon_cmpt* mon_cmpt_ptr;
struct _loc_num_cmpt* num_cmpt_ptr;
struct _loc_time_cmpt* time_cmpt_ptr;
};
extern struct __locale _current_locale;
inline int isalpha(int c) {
return ((c < 0) || (c >= 0x100)) ? 0 : (int)(_current_locale.ctype_cmpt_ptr->ctype_map_ptr[c] & 0x1);
}
inline int isdigit(int c) {
return ((c < 0) || (c >= 0x100)) ? 0 : (int)(_current_locale.ctype_cmpt_ptr->ctype_map_ptr[c] & 0x8);
}
inline int isspace(int c) {
return ((c < 0) || (c >= 0x100)) ? 0 : (int)(_current_locale.ctype_cmpt_ptr->ctype_map_ptr[c] & 0x100);
}
inline int toupper(int c) {
return ((c < 0) || (c >= 0x100)) ? c : (int) (_current_locale.ctype_cmpt_ptr->upper_map_ptr[c]);
}

/* Reads a whole number without a sign for the scanf and strtoul functions, character by character with
 * ReadProc. base 0 means that 0x and a leading 0 choose the base. *negative tells about a minus sign, *overflow
 * about a number that is too large. */
unsigned long long __strtoull(int base, int max_width, int (*ReadProc)(void *, int, int), void *ReadProcArg, int* chars_scanned, int* negative, int* overflow) {
    /* 1 start, 2 after the sign, 4 after a first 0, 8 a digit is needed, 16 digits, 32 done, 64 failed */
    int scan_state = 1;
    int count = 0;
    int spaces = 0;
    unsigned long long value = 0;
    unsigned long long value_max = 0;
    unsigned long long ullmax = 0xFFFFFFFFFFFFFFFF;
    int c;

    *negative = *overflow = 0;

    /* not a possible base */
    if (base < 0 || base == 1 || base > 36 || max_width < 1) {
        scan_state = 64;
    }
    else {
        c = fetch();
    }

    if (base != 0) {
        /* largest value that can still be multiplied with the base */
        value_max = 0xFFFFFFFFFFFFFFFF / base;
    }

    while (count <= max_width && c != -1 && !final_state(scan_state)) {
        switch (scan_state) {
            case 1:
                /* white space does not count for the width */
                if (isspace(c)) {
                    c = fetch();
                    count--;
                    spaces++;
                    break;
                }

                if (c == '+') {
                    c = fetch();
                }
                else if (c == '-') {
                    c = fetch();
                    *negative = 1;
                }

                scan_state = 2;
                break;
            
            case 2:
                if (base == 0 || base == 16) {
                    if (c == '0') {
                        scan_state = 4;
                        c = fetch();
                        break;
                    }
                }

                scan_state = 8;
                break;

            case 4:
                /* 0x: hexadecimal */
                if (c == 'X' || c == 'x') {
                    base = 16;
                    scan_state = 8;
                    c = fetch();
                    break;
                }

                if (base == 0) {
                    base = 8;
                }

                scan_state = 16;
                break;

            case 8:
            case 16:
                if (base == 0) {
                    base = 10;
                }

                if (!value_max) {
                    value_max = ullmax / base;
                }

                if (isdigit(c)) {
                    /* a digit that the base does not have ends the number */
                    if ((c -= '0') >= base) {
                        if (scan_state == 16) {
                            scan_state = 32;
                        }
                        else {
                            scan_state = 64;
                        }

                        c += '0';
                        break;
                    }
                }
                else if (!isalpha(c) || (toupper(c) - 'A' + 10) >= base) {
                    if (scan_state == 16) {
                        scan_state = 32;
                    }
                    else {
                        scan_state = 64;
                    }
                    
                    break;
                }
                else {
                    c = toupper(c) - 'A' + 10;
                }

                /* would the next digit be too much? */
                if (value > value_max) {
                    *overflow = 1;
                }

                value *= base;

                if (c > (ullmax - value)) {
                    *overflow = 1;
                }

                value += c;
                scan_state = 16;
                c = fetch();
                break;
        }
    }

    /* no number found */
    if (!success(scan_state)) {
        count = 0;
        value = 0;
        *chars_scanned = 0;
    }
    else {
        count--;
        *chars_scanned = count + spaces;
    }

    /* give the last character back */
    unfetch(c);
    return value;
}
