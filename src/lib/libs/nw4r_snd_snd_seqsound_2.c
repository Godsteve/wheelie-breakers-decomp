/* lib/libs/nw4r_snd_snd_seqsound_2.c  0x80203EBC-0x80203EE8. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __sinit_snd_SeqSound_cpp(void);
extern s32 lbl_803B28A8;
extern M2C_UNK nw4r_snd_BasicSound_typeInfo;
s32 nw4r_snd_SeqSound_GetBasicPlayer(s32 arg0);
s32 nw4r_snd_SeqSound_GetBasicPlayer_const(s32 arg0);
s32 *nw4r_snd_SeqSound_GetRuntimeTypeInfo(void);
u8 nw4r_snd_SeqSound_IsPrepared(void *arg0);

/* 80203EBC size 0x8 likely: vtable 802A3218, object order */
s32 nw4r_snd_SeqSound_GetBasicPlayer(s32 arg0) {
    return arg0 + 0x100;
}

/* 80203EC4 size 0x8 likely: vtable 802A3218, object order */
s32 nw4r_snd_SeqSound_GetBasicPlayer_const(s32 arg0) {
    return arg0 + 0x100;
}

/* 80203ECC size 0x8 likely: vtable 802A3218, object order */
u8 nw4r_snd_SeqSound_IsPrepared(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x295);
}

/* 80203ED4 size 0x8 likely: vtable 802A3218, object order */
s32 *nw4r_snd_SeqSound_GetRuntimeTypeInfo(void) {
    return &lbl_803B28A8;
}

/* 80203EDC size 0xC proven: listed in the .ctors table at 80243414; static initialiser */
#define lbl_803B28A8 (*(M2C_UNK * *)&lbl_803B28A8)
void __sinit_snd_SeqSound_cpp(void) {
    lbl_803B28A8 = &nw4r_snd_BasicSound_typeInfo;
}
#undef lbl_803B28A8
