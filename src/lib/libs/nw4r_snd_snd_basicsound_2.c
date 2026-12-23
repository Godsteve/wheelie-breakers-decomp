/* lib/libs/nw4r_snd_snd_basicsound_2.c  0x801FCABC-0x801FCAF4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void DetachGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(void *arg0);
void DetachSound__Q34nw4r3snd11SoundHandleFv(void **arg0);
void DetachTempGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(void *arg0);
s32 IsAttachedGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(void *arg0);
s32 IsAttachedTempGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(void *arg0);

/* 801FCABC size 0x14 exact match: vtable 802A2E60, object order, behaviour */
s32 IsAttachedGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 8) != 0;
}

/* 801FCAD0 size 0x14 exact match: vtable 802A2E60, object order, behaviour */
s32 IsAttachedTempGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC) != 0;
}

/* 801FCAE4 size 0x8 exact match: vtable 802A2E60, object order, behaviour */
void DetachGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(void *arg0) {
    DetachSound__Q34nw4r3snd11SoundHandleFv(M2C_FIELD(arg0, void ***, 8));
}

/* 801FCAEC size 0x8 exact match: vtable 802A2E60, object order, behaviour */
void DetachTempGeneralHandle__Q44nw4r3snd6detail10BasicSoundFv(void *arg0) {
    DetachSound__Q34nw4r3snd11SoundHandleFv(M2C_FIELD(arg0, void ***, 0xC));
}
