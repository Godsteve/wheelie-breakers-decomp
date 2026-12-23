/* lib/libs/nw4r_snd_snd_voice_2.c  0x80211304-0x802113A0. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void StopFinished__Q44nw4r3snd6detail5VoiceFv(void *arg0);
s32 nw4r_snd_AxVoice_IsPlayFinished(void *arg0);

/* 80211304 size 0x9C likely: vtable 802A34BC, up to 4x2 AxVoices, dirty flags at +0xA2 */
void StopFinished__Q44nw4r3snd6detail5VoiceFv(void *arg0) {
    M2C_UNK (*temp_r12)(void *, M2C_UNK, s32);
    s32 var_r31;
    void *temp_r3;

    if (((s32) M2C_FIELD(arg0, u8 *, 0x9C) != 0) && ((s32) M2C_FIELD(arg0, u8 *, 0x9E) != 0)) {
        temp_r3 = M2C_FIELD(arg0, void **, 0xC);
        var_r31 = 0;
        if ((temp_r3 != NULL) && (nw4r_snd_AxVoice_IsPlayFinished(temp_r3) != 0)) {
            var_r31 = 1;
        }
        if (var_r31 != 0) {
            temp_r12 = M2C_FIELD(arg0, M2C_UNK (**)(void *, M2C_UNK, s32), 0x94);
            if (temp_r12 != NULL) {
                temp_r12(arg0, 0, M2C_FIELD(arg0, s32 *, 0x98));
            }
            M2C_FIELD(arg0, u8 *, 0x9E) = 0U;
            M2C_FIELD(arg0, s8 *, 0x9D) = 0;
        }
    }
}
