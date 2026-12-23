/* lib/libs/sound_sdy_file_part3.c  0x801E8AE0-0x801E8B40. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 Sdy_BankHeapElement_dtor(s32 arg0, s32 arg1);
void __dl__FPv(s32 arg0);
s32 **__dt__Q34nw4r3snd9SoundHeapFv(s32 **arg0, s32 arg1);
void fn_801E8B3C(void);

/* 801E8AE0 size 0x5C likely: array element destructor calling SoundHeap dtor */
s32 Sdy_BankHeapElement_dtor(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        __dt__Q34nw4r3snd9SoundHeapFv(arg0 + 8, -1);
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}

/* 801E8B3C size 0x4 none:  */
void fn_801E8B3C(void) {

}
