/* lib/libs/sound_sdy_remote_2.c  0x801F0824-0x801F089C. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"


/* 801F0824 size 0x78 likely: remote speaker commands, jump table entry */
#pragma cplusplus on
extern "C" {
void Sdy_Lock(void);
void Sdy_Unlock(void);
struct RemoteSpeakerManager *GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(void);
struct RemoteSpeaker *GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(struct RemoteSpeakerManager *self, s32 channel);
s32 Setup__Q34nw4r3snd13RemoteSpeakerFPFll_v(struct RemoteSpeaker *self, void (*callback)(s32 channel, s32 result));
bool nw4r_snd_RemoteSpeaker_IsEnabledOutput(struct RemoteSpeaker *self);
void Sdy_RemoteSpeakerConnectCallback(s32 channel, s32 result);

/* Sets the speakers of the Wii Remotes up again after the HOME menu, as far as they were in use. The loop
 * covers only the first three remotes. Always returns 0. */
s32 Sdy_RestoreRemoteSpeakers(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        Sdy_Lock();
        if (nw4r_snd_RemoteSpeaker_IsEnabledOutput(GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(), i)) == true) {
            Setup__Q34nw4r3snd13RemoteSpeakerFPFll_v(GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(), i), Sdy_RemoteSpeakerConnectCallback);
        }
        Sdy_Unlock();
    }
    return 0;
}
}
#pragma cplusplus reset
