/* lib/libs/nw4r_snd_snd_sound3dmanager.c  0x801F0554-0x801F05B4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __dl__FPv(s32 arg0);
s32 __dt__Q34nw4r3snd14Sound3DManagerFv(s32 arg0, s32 arg1);
void *__dt__Q44nw4r2ut6detail12LinkListImplFv(void *arg0, s32 arg1);

/* 801F0554 size 0x60 likely: target of the this-adjusting thunk in vtable 802A32C8 */
s32 __dt__Q34nw4r3snd14Sound3DManagerFv(s32 arg0, s32 arg1) {
    void *temp_r3;

    if (arg0 != 0) {
        temp_r3 = arg0 + 0xC;
        if (temp_r3 != NULL) {
            __dt__Q44nw4r2ut6detail12LinkListImplFv(temp_r3, 0);
        }
        if (arg1 > 0) {
            __dl__FPv(arg0);
        }
    }
    return arg0;
}
