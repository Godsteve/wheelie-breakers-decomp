/* lib/libs/nw4r_snd_snd_sound3dengine__8020612C.c: __ct__Q34nw4r3snd13Sound3DEngineFv. Belongs to lib/libs/nw4r_snd_snd_sound3dengine.c, kept apart because its declarations differ from its neighbours'. */
/* 8020612C size 0x30 likely: vtable 802A32A8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" const void* const nw4r_snd_Sound3DEngine_vtable[];

static const f32 PI = 3.1415927f;

/* Sets the speaker positions the pan calculation assumes, measured in radians from straight ahead.
 * initPan is added to the front/rear value; here it is 0. */
extern "C" Sound3DEngine* __ct__Q34nw4r3snd13Sound3DEngineFv(Sound3DEngine* self) {
    SetVtable(self, nw4r_snd_Sound3DEngine_vtable);
    self->panSettings_.stereoSpeakerAngle = PI / 4.0f; /* 45 degrees */
    self->panSettings_.frontSpeakerAngle = PI / 6.0f;  /* 30 degrees */
    self->panSettings_.rearSpeakerAngle = PI * 2.0f / 3.0f; /* 120 degrees */
    self->panSettings_.initPan = 0.0f;
    return self;
}
