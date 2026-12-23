/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801C88F0.c: init_volume__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C88F0 size 0x200 likely: reads WPAD speaker volume, sets speaker frames */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib).
 * The function in front of this one comes first in the file too: together they decide where the numbers lie. */
#include "801C8514.c"

extern "C" {
u8 WPADGetSpeakerVolume(void);
void WPADSetSpeakerVolume(u8 volume);
void setSpeakerVol__Q210homebutton10ControllerFf(Controller *controller, f32 volume);
void connect__Q210homebutton10ControllerFv(Controller *controller);
}

#define VOLUME_BARS 10
#define SPEAKER_MAXIMUM 127                         /* loudest setting of the remote library */

/* Returns the volume of the console settings as a number of bars. */
inline int GetVolume() {
    return 0.9f + (f32)VOLUME_BARS / SPEAKER_MAXIMUM * WPADGetSpeakerVolume();
}

/* Reads the volume of the speakers and shows it. The remotes themselves are set to full volume while the menu is
   open: each sound is scaled by the menu, so that a new setting is heard at once. */
extern "C" void init_volume__Q210homebutton10HomeButtonFv(HomeButton *menu) {
    int i;

    menu->mVolumeNum = GetVolume();
    WPADSetSpeakerVolume(SPEAKER_MAXIMUM);

    for (i = 0; i < 4; i++) {
        setSpeakerVol__Q210homebutton10ControllerFf(menu->getController(i), menu->mVolumeNum / (f32)VOLUME_BARS);
        connect__Q210homebutton10ControllerFv(menu->getController(i));
    }
    for (i = 0; i < VOLUME_BARS; i++) {
        if (i < menu->mVolumeNum) {
            menu->startGroupAnimation(i + GROUP_VOLUME_0, ANIM_VOLUME_YELLOW);
        } else {
            menu->startGroupAnimation(i + GROUP_VOLUME_0, ANIM_VOLUME_GREY);
        }
    }
}
