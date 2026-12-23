/* wb-flags: -ipa file -inline auto -fp_contract off -str reuse,pool,readonly */
/* Settings of the MSL library; source: libs/petari/src/MSL_C/printf.c */
enum justification_options { left_justification, right_justification, zero_fill };

enum sign_options { only_minus, sign_always, space_holder };

enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    long_long_argument,
    wchar_argument,
    intmax_argument,
    size_t_argument,
    ptrdiff_argument,
    long_double_argument
};

typedef struct {
    /* 0x0 */ unsigned char justification_options;
    /* 0x1 */ unsigned char sign_options;
    /* 0x2 */ unsigned char precision_specified;
    /* 0x3 */ unsigned char alternate_form;
    /* 0x4 */ unsigned char argument_options;
    /* 0x5 */ unsigned char conversion_char;
    /* 0x8 */ int field_width;
    /* 0xC */ int precision;
} print_format;

/* Writes a whole number as text for the printf functions. The text is built from the right: buff is the end of
 * the buffer, and the start of the text is returned. Returns 0 when it does not fit. */
char* long2str(long num, char* buff, print_format format) {
    unsigned long unsigned_num, base;
    char* p;
    int n, digits;
    int minus = 0;
    unsigned_num = num;
    minus = 0;

    p = buff;
    *--p = 0;
    digits = 0;

    /* zero with precision 0 gives an empty text */
    if (!num && !format.precision && !(format.alternate_form && format.conversion_char == 'o')) {
        return p;
    }

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;

        if (num < 0) {
            /* the smallest number has no positive partner; its bits are right already */
            if (num != 0x80000000) {
                unsigned_num = -num;
            }

            minus = 1;
        }
        break;

    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;

    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;

    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    do {
        /* one digit after the other, the last one first */
        n = unsigned_num % base;
        unsigned_num /= base;

        if (n < 10) {
            n += '0';
        } else {
            n -= 10;

            if (format.conversion_char == 'x') {
                n += 'a';
            } else {
                n += 'A';
            }
        }

        *--p = n;
        ++digits;
    } while (unsigned_num != 0);

    /* # with octal: start with a 0 */
    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    /* fill with zeros: leave room for the sign and for 0x */
    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;

        if (minus || format.sign_options != only_minus)
            --format.precision;

        if (base == 16 && format.alternate_form)
            format.precision -= 2;
    }

    /* too long for the buffer */
    if (buff - p + format.precision > 509)
        return (0);

    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        /* 0x or 0X */
        *--p = format.conversion_char;
        *--p = '0';
    }

    /* sign */
    if (minus) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}
