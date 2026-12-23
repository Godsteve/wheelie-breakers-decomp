/* lib/libs/rvl_sdk_homebuttonmenulib_hbmremotespk__801C5D98.c: UpdateSpeaker__Q210homebutton9RemoteSpkFP7OSAlarmP9OSContext. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmremotespk.c, kept apart because its declarations differ from its neighbours'. */
/* 801C5D98 size 0x268 likely: position in the library object order, behaviour and call structure */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 */
#include "wb/hbm_remote.h"

extern "C" {
int OSDisableInterrupts(void);
int OSRestoreInterrupts(int enabled);
int WPADIsSpeakerEnabled(s32 chan);
int WPADCanSendStreamData(s32 chan);
s32 WPADSendStreamData(s32 chan, void *data, u16 length);
s32 WENCGetEncodeData(WENCInfo *info, u32 flag, const s16 *pcm, s32 samples, u8 *adpcm);
}

namespace homebutton {

#define PACKET_SAMPLES 40               /* sound data that goes out in one packet ... */
#define PACKET_BYTES 20                 /* ... and its size after encoding, 4 bits a sample */
#define MAX_VOLUME 10
#define MAX_FAILED_TRIES 60

/* Copies the samples of one packet at the wanted volume. At the end of a sound the rest of the
   packet is filled with silence. Returns true for such a last packet. */
static bool CopyWithVolume(const s16 *src, s16 *dst, int volume, u32 samples) {
    u32 count = samples <= PACKET_SAMPLES ? samples : PACKET_SAMPLES;
    int i;

    for (i = 0; i < count; i++) {
        *dst++ = *src++ * volume / MAX_VOLUME;
    }
    if (samples > PACKET_SAMPLES) {
        return false;
    }
    count = PACKET_SAMPLES - samples;
    for (i = 0; i < count; i++) {
        *dst++ = 0;
    }
    return true;
}

/* Called by an alarm, once for each packet the speakers need. Sends the next piece of sound to every
   remote that is playing something. A remote that stays busy for too long loses its sound. */
void RemoteSpk::UpdateSpeaker(OSAlarm *alarm, OSContext *context) {
    s16 pcm[PACKET_SAMPLES];
    u8 adpcm[PACKET_BYTES];

    if (GetInstance() == NULL) {
        return;
    }
    ChanInfo *channel = GetInstance()->info;

    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++, channel++) {
        if (channel->in_pcm != NULL && WPADIsSpeakerEnabled(i)) {
            int enabled = OSDisableInterrupts();

            if (WPADCanSendStreamData(i)) {
                CopyWithVolume(channel->in_pcm, pcm, channel->vol, channel->length / sizeof(s16));
                /* flag 1: go on with the state of the last packet */
                WENCGetEncodeData(&channel->wencinfo, channel->first ? 0 : 1, pcm, PACKET_SAMPLES, adpcm);
                WPADSendStreamData(i, adpcm, PACKET_BYTES);

                channel->first = false;
                channel->cannotSendCnt = 0;
                channel->in_pcm += PACKET_SAMPLES;
                channel->length -= PACKET_SAMPLES * sizeof(s16);
                if (channel->length <= 0) {
                    channel->seId = -1;
                    channel->in_pcm = NULL;
                }
            } else {
                channel->cannotSendCnt++;
                if (channel->cannotSendCnt > MAX_FAILED_TRIES) {
                    channel->in_pcm = NULL;
                }
            }
            OSRestoreInterrupts(enabled);
        }
    }
}

}
