/* lib/libs/rvl_sdk_homebuttonmenulib_hbmremotespk_2.c  0x801C6260-0x801C62B4. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void OSCancelAlarm(void *arg0);
void Stop__Q210homebutton9RemoteSpkFv(s32 remoteSpk);

/* 801C6260 size 0x54 likely: position in the library object order, behaviour and call structure */
/* Stops the remote speaker player: cancels the common alarm at +0x1A0 and the alarm of each of the four
 * channels (0x68 bytes each, the alarm comes first). */
void Stop__Q210homebutton9RemoteSpkFv(s32 remoteSpk) {
    s32 channel;
    s32 channelInfo;

    channelInfo = remoteSpk;
    OSCancelAlarm(remoteSpk + 0x1A0);
    channel = 0;
    do {
        OSCancelAlarm((void *) channelInfo);
        channel += 1;
        channelInfo += 0x68;
    } while (channel < 4);
}
