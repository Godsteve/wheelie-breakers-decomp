/* lib/libs/nw4r_snd_snd_basicsound_2_part2.c  0x801FCB34-0x801FCB88. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
void __sinit_snd_BasicSound_cpp(void);
s32 *nw4r_snd_BasicSound_GetRuntimeTypeInfo(void);
s32 nw4r_snd_BasicSound_dtor(s32 arg0, s32 arg1);
extern s32 nw4r_snd_BasicSound_typeInfo;

/* 801FCB34 size 0x40 likely: vtable 802A2E60, object order, behaviour */
s32 nw4r_snd_BasicSound_dtor(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg1 > 0)) {
        __dl__FPv(arg0);
    }
    return arg0;
}

/* 801FCB74 size 0x8 likely: vtable 802A2E60, object order, behaviour */
s32 *nw4r_snd_BasicSound_GetRuntimeTypeInfo(void) {
    return &nw4r_snd_BasicSound_typeInfo;
}

/* 801FCB7C size 0xC proven: listed in the .ctors table at 80243414; static initialiser */
void __sinit_snd_BasicSound_cpp(void) {
    nw4r_snd_BasicSound_typeInfo = 0;
}
