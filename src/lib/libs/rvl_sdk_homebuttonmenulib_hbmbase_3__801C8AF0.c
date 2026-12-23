/* lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3__801C8AF0.c: init_sound__Q210homebutton10HomeButtonFv. Belongs to lib/libs/rvl_sdk_homebuttonmenulib_hbmbase_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801C8AF0 size 0x130 guess: saves VI/AX state and shuts video output callbacks */
#include "wb/libs.h"

/* wb-flags: -lang=c++ -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off -sdata 0 -sdata2 0 -DNDEBUG=1 -DTARGET_RVL -i src_hand -i libs/ipl/include/global -i libs/ipl/libs/NW4R/include -i libs/ipl/libs/RVL_SDK/include -i libs/ipl/libs/MSL/include */
/* Based on HBMBase.cpp of the CC0 project ogws (libs/ogws/src/homebuttonMiniLib).
 * The function in front of this one comes first in the file too: together they decide where the numbers lie. */
#include "801C88F0.c"

void HBMFreeMem(void *block);

namespace homebutton {
void SetSoundMode(u32 mode);
}

struct Reverb { /* size 0x160, settings of the echo */
    /* 0x000 */ u8 unk000[0x148];
    /* 0x148 */ f32 coloration;
    /* 0x14C */ f32 mix;
    /* 0x150 */ f32 time;
    /* 0x154 */ f32 damping;
    /* 0x158 */ f32 preDelay;
    /* 0x15C */ f32 crosstalk;
};
/* the menu, with the members for the echo that hbm_home_button.h leaves out */
struct HomeButtonReverb {
    /* 0x000 */ u8 otherMembers[0x62C];
    /* 0x62C */ void *oldAlloc;                     /* these belong to the game and are put back at the end */
    /* 0x630 */ void *oldFree;
    /* 0x634 */ Reverb reverb;
    /* 0x794 */ void *oldCallback;
    /* 0x798 */ void *oldContext;
};

extern "C" {
u16 AXGetAuxAReturnVolume(void);
u16 AXGetAuxBReturnVolume(void);
u16 AXGetAuxCReturnVolume(void);
void AXSetAuxAReturnVolume(u16 volume);
void AXSetAuxBReturnVolume(u16 volume);
void AXSetAuxCReturnVolume(u16 volume);
void AXFXGetHooks(void **alloc, void **free);
void AXFXSetHooks(void *(*alloc)(u32), void (*free)(void *));
void AXGetAuxACallback(void **callback, void **context);
void AXRegisterAuxACallback(void (*callback)(void *, void *), void *context);
int AXFXReverbHiInit(Reverb *reverb);
void AXFXReverbHiCallback(void *data, void *context);
u8 SCGetSoundMode(void);
}

#define FULL_VOLUME 0x8000

/* Takes over the sound hardware from the game: notes the settings of the game and sets up an echo for the
   menu. The game is told before and after it, so that it can stop its own sounds. */
extern "C" void init_sound__Q210homebutton10HomeButtonFv(HomeButton *menu) {
    HomeButtonReverb *work = (HomeButtonReverb *)menu;

    if (menu->mpHBInfo->sound_callback != NULL) {
        menu->mpHBInfo->sound_callback(SOUND_EVENT_INIT, 0);
    }

    menu->mAppVolume[0] = AXGetAuxAReturnVolume();
    menu->mAppVolume[1] = AXGetAuxBReturnVolume();
    menu->mAppVolume[2] = AXGetAuxCReturnVolume();
    AXFXGetHooks(&work->oldAlloc, &work->oldFree);
    AXGetAuxACallback(&work->oldCallback, &work->oldContext);
    AXFXSetHooks(HBMAllocMem, HBMFreeMem);

    work->reverb.preDelay = 0.0f;
    work->reverb.time = 2.5f;
    work->reverb.coloration = 0.5f;
    work->reverb.damping = 0.0f;
    work->reverb.crosstalk = 0.0f;
    work->reverb.mix = 1.0f;
    AXFXReverbHiInit(&work->reverb);
    AXRegisterAuxACallback(AXFXReverbHiCallback, &work->reverb);

    AXSetAuxAReturnVolume(FULL_VOLUME);
    AXSetAuxBReturnVolume(0);
    AXSetAuxCReturnVolume(0);

    if (menu->mpHBInfo->sound_callback != NULL) {
        menu->mpHBInfo->sound_callback(SOUND_EVENT_POST_INIT, 0);
    }
    SetSoundMode(SCGetSoundMode());
    menu->mEndInitSoundFlag = true;
}
