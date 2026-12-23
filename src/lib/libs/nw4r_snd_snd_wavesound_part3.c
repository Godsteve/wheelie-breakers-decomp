/* lib/libs/nw4r_snd_snd_wavesound_part3.c  0x80214B38-0x80214B80. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __sinit_snd_WaveSound_cpp(void);
extern M2C_UNK nw4r_snd_BasicSound_typeInfo;
void nw4r_snd_WaveSoundHandle_DetachSound(void **arg0);
void nw4r_snd_WaveSound_DetachTempSpecialHandle(void *arg0);
s32 nw4r_snd_WaveSound_GetBasicPlayer(s32 arg0);
s32 nw4r_snd_WaveSound_GetBasicPlayer_const(s32 arg0);
s32 *nw4r_snd_WaveSound_GetRuntimeTypeInfo(void);
s32 nw4r_snd_WaveSound_IsAttachedTempSpecialHandle(void *arg0);
u8 nw4r_snd_WaveSound_IsPrepared(void *arg0);
extern s32 nw4r_snd_WaveSound_typeInfo;

/* 80214B38 size 0x14 likely: vtable 802A34E0, WsdPlayer at +0x100 */
s32 nw4r_snd_WaveSound_IsAttachedTempSpecialHandle(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x234) != 0;
}

/* 80214B4C size 0x8 likely: vtable 802A34E0, WsdPlayer at +0x100 */
void nw4r_snd_WaveSound_DetachTempSpecialHandle(void *arg0) {
    nw4r_snd_WaveSoundHandle_DetachSound(M2C_FIELD(arg0, void ***, 0x234));
}

/* 80214B54 size 0x8 likely: vtable 802A34E0, WsdPlayer at +0x100 */
s32 nw4r_snd_WaveSound_GetBasicPlayer(s32 arg0) {
    return arg0 + 0x100;
}

/* 80214B5C size 0x8 likely: vtable 802A34E0, WsdPlayer at +0x100 */
s32 nw4r_snd_WaveSound_GetBasicPlayer_const(s32 arg0) {
    return arg0 + 0x100;
}

/* 80214B64 size 0x8 likely: vtable 802A34E0, WsdPlayer at +0x100 */
u8 nw4r_snd_WaveSound_IsPrepared(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x23C);
}

/* 80214B6C size 0x8 likely: vtable 802A34E0, WsdPlayer at +0x100 */
s32 *nw4r_snd_WaveSound_GetRuntimeTypeInfo(void) {
    return &nw4r_snd_WaveSound_typeInfo;
}

/* 80214B74 size 0xC proven: listed in the .ctors table at 80243414; static initialiser */
#define nw4r_snd_WaveSound_typeInfo (*(M2C_UNK * *)&nw4r_snd_WaveSound_typeInfo)
void __sinit_snd_WaveSound_cpp(void) {
    nw4r_snd_WaveSound_typeInfo = &nw4r_snd_BasicSound_typeInfo;
}
#undef nw4r_snd_WaveSound_typeInfo
