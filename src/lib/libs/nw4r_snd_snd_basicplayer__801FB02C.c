/* lib/libs/nw4r_snd_snd_basicplayer__801FB02C.c: nw4r_snd_BasicPlayer_ctor. Belongs to lib/libs/nw4r_snd_snd_basicplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 801FB02C size 0x2F4 likely: vtable 802A2E38, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
#define NULL 0
#define AUX_BUS_NUM   3
#define REMOTE_NUM    4
#define VOICE_OUT_MAX 4
#define NO_ID         0xFFFFFFFF

/* Parameters of the single voices of a sound */
struct VoiceOutParam {
    f32 volume;             // 0x00
    f32 pitch;              // 0x04
    f32 pan;                // 0x08
    f32 surroundPan;        // 0x0C
    f32 fxSend;             // 0x10
    f32 lpfFreq;            // 0x14

    VoiceOutParam() : volume(1.0f), pitch(1.0f), pan(0.0f), surroundPan(0.0f), fxSend(0.0f), lpfFreq(0.0f) {}
};

extern "C" const void* const nw4r_snd_BasicPlayer_vtable[];

/* What all players have in common: the parameters a sound is mixed with. */
struct BasicPlayer {
    const void* virtualTable;           // 0x00
    f32 volume;                         // 0x04
    f32 pitch;                          // 0x08
    f32 pan;                            // 0x0C
    f32 surroundPan;                    // 0x10
    f32 lpfFreq;                        // 0x14
    int remoteFilter;                   // 0x18
    int outputLine;                     // 0x1C
    f32 mainOutVolume;                  // 0x20
    f32 mainSend;                       // 0x24
    int panMode;                        // 0x28
    int panCurve;                       // 0x2C
    f32 fxSend[AUX_BUS_NUM];            // 0x30
    f32 remoteOutVolume[REMOTE_NUM];    // 0x3C
    f32 remoteSend[REMOTE_NUM];         // 0x4C
    f32 remoteFxSend[REMOTE_NUM];       // 0x5C
    VoiceOutParam voiceOut[VOICE_OUT_MAX];  // 0x6C
    u32 id;                             // 0xCC

    BasicPlayer() : virtualTable(nw4r_snd_BasicPlayer_vtable) {
        InitParam();
        id = NO_ID;
        InitParam();        /* sets the same values once more */
    }

    void InitParam() {
        volume = 1.0f;
        pitch = 1.0f;
        pan = 0.0f;
        surroundPan = 0.0f;
        lpfFreq = 0.0f;
        remoteFilter = 0;
        outputLine = 1;
        mainOutVolume = 1.0f;
        mainSend = 0.0f;
        panMode = 0;
        panCurve = 0;

        for (int i = 0; i < AUX_BUS_NUM; i++) {
            fxSend[i] = 0.0f;
        }
        for (int i = 0; i < REMOTE_NUM; i++) {
            remoteOutVolume[i] = 1.0f;
            remoteSend[i] = 0.0f;
            remoteFxSend[i] = 0.0f;
        }
        for (int i = 0; i < VOICE_OUT_MAX; i++) {
            voiceOut[i].volume = 1.0f;
            voiceOut[i].pitch = 1.0f;
            voiceOut[i].pan = 0.0f;
            voiceOut[i].surroundPan = 0.0f;
            voiceOut[i].fxSend = 0.0f;
            voiceOut[i].lpfFreq = 0.0f;
        }
    }
};

/* The constructor under the name that the rest of the library calls it by. */
extern "C" void nw4r_snd_BasicPlayer_ctor(BasicPlayer* self) {
    self->__ct();
}
