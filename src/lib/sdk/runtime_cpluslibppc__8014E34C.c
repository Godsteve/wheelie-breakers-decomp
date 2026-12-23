/* lib/sdk/runtime_cpluslibppc__8014E34C.c: __throw_catch_compare. Belongs to lib/sdk/runtime_cpluslibppc.c, kept apart because its declarations differ from its neighbours'. */
/* 8014E34C size 0x23C likely: compares thrown and caught type strings */
#include "wb/sdk.h"

/* wb-cc: GC/3.0a5 */
/* wb-flags: -inline auto,level=8 -fp_contract off -Cpp_exceptions on -str reuse,pool,readonly */
/* Metrowerks C++ runtime (CPlusLibPPC.cp): does a catch block take a thrown type? */

/* Type names: "P" pointer, "R" reference, "C" const, "V" volatile, "v" void; a class is "!name!offset!name!offset!!",
   a pointer to a class starts with "*" instead of "!". The offset is that of the base class. */
s8 __throw_catch_compare(const char *throwType, const char *catchType, s32 *offsetResult) {
    const char *thrown;
    const char *caught;

    *offsetResult = 0;

    if ((caught = catchType) == 0) {
        return 1; /* catch (...) */
    }
    thrown = throwType;

    if (*caught == 'P') {
        /* catch (void *) takes all pointers */
        ++caught;
        if (*caught == 'C') {
            ++caught;
        }
        if (*caught == 'V') {
            ++caught;
        }
        if (*caught == 'v') {
            if (*thrown == 'P' || *thrown == '*') {
                return 1;
            }
        }
        caught = catchType;
    }

    switch (*thrown) {
        case '*':
        case '!':
            /* class or pointer to class: look through the base classes */
            if (*thrown++ != *caught++) {
                return 0;
            }
            for (;;) {
                if (*thrown == *caught++) {
                    if (*thrown++ == '!') {
                        s32 offset;

                        for (offset = 0; *thrown != '!';) {
                            offset = offset * 10 + *thrown++ - '0';
                        }
                        *offsetResult = offset;
                        return 1;
                    }
                } else {
                    while (*thrown++ != '!') {
                    }
                    while (*thrown++ != '!') {
                    }
                    if (*thrown == 0) {
                        return 0;
                    }
                    caught = catchType + 1;
                }
            }
            return 0;
    }

    while ((*thrown == 'P' || *thrown == 'R') && *thrown == *caught) {
        ++thrown;
        ++caught;
        if (*caught == 'C') {
            if (*thrown == 'C') {
                ++thrown;
            }
            ++caught;
        }
        if (*thrown == 'C') {
            return 0;
        }
        if (*caught == 'V') {
            if (*thrown == 'V') {
                ++thrown;
            }
            ++caught;
        }
        if (*thrown == 'V') {
            return 0;
        }
    }

    for (; *thrown == *caught; ++thrown, ++caught) {
        if (*thrown == 0) {
            return 1;
        }
    }
    return 0;
}
