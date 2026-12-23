/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
#include "wb/lib_r4g.h"

using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* The record that keeps the last result of the 3D sound calculation (801E41D8). It starts with the default
   values of the class. The constructor runs when the program starts. */
struct AmbientParam : public SoundParam {
    VoiceOutParam voiceOut[4];
};

static AmbientParam sDefaultAmbientParam;
