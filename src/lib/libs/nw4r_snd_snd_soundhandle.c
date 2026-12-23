/* lib/libs/nw4r_snd_snd_soundhandle.c  0x8020B130-0x8020B17C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void DetachTempGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(void *arg0);
s32 IsAttachedTempGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(void *arg0);
void detail_AttachSoundAsTempHandle__Q34nw4r3snd11SoundHandleFPQ44nw4r3snd6detail10BasicSound(void **arg0, void *arg1);

/* 8020B130 size 0x4C guess: attach variant 1 */
void detail_AttachSoundAsTempHandle__Q34nw4r3snd11SoundHandleFPQ44nw4r3snd6detail10BasicSound(void **arg0, void *arg1) {
    *arg0 = arg1;
    if (IsAttachedTempGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(arg1) != 0) {
        DetachTempGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(*arg0);
    }
    M2C_FIELD(*arg0, void ***, 0xC) = arg0;
}
