/* lib/libs/sound_sdy_play_4__801F0628.c: fn_801F0628. Belongs to lib/libs/sound_sdy_play_4.c, kept apart because its declarations differ from its neighbours'. */
/* 801F0628 size 0x1C none:  */
#include "wb/libs.h"

typedef struct SdyListener { /* size 0xBC */
    u8 unk00[0xBC];
} SdyListener;
extern SdyListener lbl_8036E930[4];
void *Sdy_Listener_dtor(void *self, s16 deleteFlag);
void __destroy_arr(void *block, void *(*destructor)(void *, s16), u32 size, u32 count);

/* destroys the four listeners when the program ends */
void fn_801F0628(void) {
    __destroy_arr(lbl_8036E930, Sdy_Listener_dtor, sizeof(SdyListener), 4);
}
