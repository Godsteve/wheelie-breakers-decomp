/* lib/libs/nw4r_snd_snd_strmsound_part3.c  0x80210648-0x80210690. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void __sinit_snd_StrmSound_cpp(void);
extern M2C_UNK nw4r_snd_BasicSound_typeInfo;
void nw4r_snd_StrmSoundHandle_DetachSound(void **arg0);
void nw4r_snd_StrmSound_DetachTempSpecialHandle(void *arg0);
s32 nw4r_snd_StrmSound_GetBasicPlayer(s32 arg0);
s32 nw4r_snd_StrmSound_GetBasicPlayer_const(s32 arg0);
s32 *nw4r_snd_StrmSound_GetRuntimeTypeInfo(void);
s32 nw4r_snd_StrmSound_IsAttachedTempSpecialHandle(void *arg0);
u8 nw4r_snd_StrmSound_IsPrepared(void *arg0);
extern s32 nw4r_snd_StrmSound_typeInfo;

/* 80210648 size 0x14 likely: vtable 802A3460, StrmPlayer at +0x100 */
s32 nw4r_snd_StrmSound_IsAttachedTempSpecialHandle(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xE34) != 0;
}

/* 8021065C size 0x8 likely: vtable 802A3460, StrmPlayer at +0x100 */
void nw4r_snd_StrmSound_DetachTempSpecialHandle(void *arg0) {
    nw4r_snd_StrmSoundHandle_DetachSound(M2C_FIELD(arg0, void ***, 0xE34));
}

/* 80210664 size 0x8 likely: vtable 802A3460, StrmPlayer at +0x100 */
s32 nw4r_snd_StrmSound_GetBasicPlayer(s32 arg0) {
    return arg0 + 0x100;
}

/* 8021066C size 0x8 likely: vtable 802A3460, StrmPlayer at +0x100 */
s32 nw4r_snd_StrmSound_GetBasicPlayer_const(s32 arg0) {
    return arg0 + 0x100;
}

/* 80210674 size 0x8 likely: vtable 802A3460, StrmPlayer at +0x100 */
u8 nw4r_snd_StrmSound_IsPrepared(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x21F);
}

/* 8021067C size 0x8 likely: vtable 802A3460, StrmPlayer at +0x100 */
s32 *nw4r_snd_StrmSound_GetRuntimeTypeInfo(void) {
    return &nw4r_snd_StrmSound_typeInfo;
}

/* 80210684 size 0xC proven: listed in the .ctors table at 80243414; static initialiser */
#define nw4r_snd_StrmSound_typeInfo (*(M2C_UNK * *)&nw4r_snd_StrmSound_typeInfo)
void __sinit_snd_StrmSound_cpp(void) {
    nw4r_snd_StrmSound_typeInfo = &nw4r_snd_BasicSound_typeInfo;
}
#undef nw4r_snd_StrmSound_typeInfo
