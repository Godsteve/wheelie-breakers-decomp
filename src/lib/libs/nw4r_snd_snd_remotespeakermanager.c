/* lib/libs/nw4r_snd_snd_remotespeakermanager.c  0x80202014-0x80202024. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

s32 GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(s32 arg0, s32 arg1);

/* 80202014 size 0x10 exact match: alarm driven, 4 RemoteSpeakers */
s32 GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(s32 arg0, s32 arg1) {
    return arg0 + (arg1 * 0xA8) + 0x38;
}
