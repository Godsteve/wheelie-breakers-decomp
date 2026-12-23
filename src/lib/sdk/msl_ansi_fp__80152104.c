/* lib/sdk/msl_ansi_fp__80152104.c: __dec2num. Belongs to lib/sdk/msl_ansi_fp.c, kept apart because its declarations differ from its neighbours'. */
/* 80152104 size 0x7B0 proven: decimal to double */
#include "wb/sdk.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -ipa file -inline auto -fp_contract off -str reuse,pool,readonly */
/* Settings of the whole MSL file ansi_fp.c: all ten functions of libs/petari/src/MSL_C/ansi_fp.c come out right with them.
   __two_exp (80151394) stands here too, because its strings come first in the string pool of the file. */
typedef struct decimal {
    char sign;
    short exponent;
    struct {
        unsigned char length;
        unsigned char text[36];
        unsigned char pad;
    } sig;
} decimal;

#define INFINITY (*(float *)__float_huge)

extern int __float_huge[];
double copysign(double x, double y);
double ldexp(double x, int exp);
double pow(double x, double y);
int __fpclassifyd(double x);
void __str2dec(decimal *d, const char *s, short exp);
void __timesdec(decimal *result, const decimal *x, const decimal *y);
void __minus_dec(decimal *z, const decimal *x, const decimal *y);
int __less_dec(const decimal *x, const decimal *y);
int __equals_dec(const decimal *x, const decimal *y);
void __num2dec_internal(decimal *d, double x);

void __two_exp(decimal *pDecimal, long exp) {
    switch (exp) {
        case -64:
            __str2dec(pDecimal, "542101086242752217003726400434970855712890625", -20);
            return;
        case -53:
            __str2dec(pDecimal, "11102230246251565404236316680908203125", -16);
            return;
        case -32:
            __str2dec(pDecimal, "23283064365386962890625", -10);
            return;
        case -16:
            __str2dec(pDecimal, "152587890625", -5);
            return;
        case -8:
            __str2dec(pDecimal, "390625", -3);
            return;
        case -7:
            __str2dec(pDecimal, "78125", -3);
            return;
        case -6:
            __str2dec(pDecimal, "15625", -2);
            return;
        case -5:
            __str2dec(pDecimal, "3125", -2);
            return;
        case -4:
            __str2dec(pDecimal, "625", -2);
            return;
        case -3:
            __str2dec(pDecimal, "125", -1);
            return;
        case -2:
            __str2dec(pDecimal, "25", -1);
            return;
        case -1:
            __str2dec(pDecimal, "5", -1);
            return;
        case 0:
            __str2dec(pDecimal, "1", 0);
            return;
        case 1:
            __str2dec(pDecimal, "2", 0);
            return;
        case 2:
            __str2dec(pDecimal, "4", 0);
            return;
        case 3:
            __str2dec(pDecimal, "8", 0);
            return;
        case 4:
            __str2dec(pDecimal, "16", 1);
            return;
        case 5:
            __str2dec(pDecimal, "32", 1);
            return;
        case 6:
            __str2dec(pDecimal, "64", 1);
            return;
        case 7:
            __str2dec(pDecimal, "128", 2);
            return;
        case 8:
            __str2dec(pDecimal, "256", 2);
            return;
    }

    {
        decimal dec, temp;
        __two_exp(&dec, ((long)((0x80000000UL & exp) >> 31) + exp) >> 1);
        __timesdec(pDecimal, &dec, &dec);

        if (exp & 0x1) {
            temp = *pDecimal;

            if (exp > 0) {
                __str2dec(&dec, "2", 0);
            }
            else {
                __str2dec(&dec, "5", -1);
            }

            __timesdec(pDecimal, &temp, &dec);
        }
    }
}

/* Turns a decimal number (digits and exponent) into the nearest double. A first guess is calculated, then
 * turned back into decimal and moved in the smallest steps until it is the best possible value. */
double __dec2num(const decimal *d)
{
    /* no digits: plus or minus zero */
    if (d->sig.length <= 0) {
        return copysign(0.0, d->sign == 0 ? 1.0 : -1.0);
    }

    switch (d->sig.text[0]) {
    case '0':
        return copysign(0.0, d->sign == 0 ? 1.0 : -1.0);
    /* infinity */
    case 'I':
        return copysign((double)INFINITY, d->sign == 0 ? 1.0 : -1.0);
    /* not a number: the bits are put together by hand */
    case 'N':
        {
            double result;
            long long *ll = (long long*)&result;
            *ll = 0x7FF0000000000000ULL;
            if (d->sign)
                *ll |= 0x8000000000000000ULL;
            *ll |= 0x0008000000000000ULL;
        
            return result;
        }
    }
    {
        static double pow_10[8] = {1e1, 1e2, 1e3, 1e4, 1e5, 1e6, 1e7, 1e8};
        decimal dec = *d;
        unsigned char *i = dec.sig.text;
        unsigned char *e = i + dec.sig.length;
        double first_guess;
        int exponent;

        /* from text digits to the values 0 to 9 */
        for (; i < e; ++i) {
            *i -= '0';
        }

        dec.exponent += dec.sig.length - 1;
        exponent = dec.exponent;
        {
            decimal max;
            /* larger than the largest double: infinity */
            __str2dec(&max, "179769313486231580793728714053034151", 308);
            if (__less_dec(&max, &dec)) {
                return copysign((double)INFINITY, d->sign == 0 ? 1.0 : -1.0);
            }   
        }

        i = dec.sig.text;
        first_guess = *i++;

        /* up to 8 digits at a time, until more digits no longer change the value */
        while (i < e) {
            unsigned long ival = 0;
            int j;
            double shifted, extended;
            int ndig = (int)(e - i) % 8;

            if (ndig == 0) {
                ndig = 8;
            }

            for (j = 0; j < ndig; ++j, ++i) {
                ival = ival * 10 + *i;
            }

            shifted = first_guess * pow_10[ndig - 1];
            extended = shifted + ival;
        
            if (ival != 0 && shifted == extended) {
                break;
            }

            first_guess = extended;
            exponent -= ndig;
        }
        /* times 10^exponent is done as times 5^exponent here and times 2^exponent below */
        if (exponent < 0) {
            first_guess /= pow(5.0, -exponent);
        }
        else {
            first_guess *= pow(5.0, exponent);
        }

        first_guess = ldexp(first_guess, exponent);

        if (__fpclassifyd(first_guess) == 2) {
            /* the guess became infinite: start from the largest double */
            first_guess = 1.7976931348623157e308;
        }

        {
            decimal feedback1, feedback2, difflow, diffhigh;
            double next_guess;
            long long *ull = (long long*)&next_guess;
            int guessed_low = 0;
            /* check the guess: turn it back into decimal */
            __num2dec_internal(&feedback1, first_guess);

            if (__equals_dec(&feedback1, &dec)) {
                goto done;
            }

            if (__less_dec(&feedback1, &dec)) {
                guessed_low = 1;
            }

            next_guess = first_guess;
            /* go to the next double up or down until the wanted value lies between two neighbours */
            while (1) {
                if (guessed_low) {
                    ++*ull;
                    if (__fpclassifyd(next_guess) == 2) {
                        goto done;
                    }
                }
                else {
                    --*ull;
                }

                __num2dec_internal(&feedback2, next_guess);
                if (guessed_low && !__less_dec(&feedback2, &dec)) {
                    break;
                }
                else if (!guessed_low && !__less_dec(&dec, &feedback2)) {
                    difflow = feedback1;
                    feedback1 = feedback2;
                    feedback2 =  difflow;
                    {
                        double temp = first_guess;
                        first_guess = next_guess;
                        next_guess = temp;
                    }
                    break;
                }
                feedback1 = feedback2;
                first_guess = next_guess;
            }

            /* take the nearer neighbour; when both are equally near, the even one */
            __minus_dec(&difflow, &dec, &feedback1);
            __minus_dec(&diffhigh, &feedback2, &dec);
            if (__equals_dec(&difflow, &diffhigh)) {
                if (*(long long*)&first_guess & 1) {
                    first_guess = next_guess;
                }
            }
            else if (!__less_dec(&difflow, &diffhigh)) {
                first_guess = next_guess;
            }
        }
        done:
            if (dec.sign) {
                first_guess = -first_guess;
            }
            return first_guess;
    }
}
