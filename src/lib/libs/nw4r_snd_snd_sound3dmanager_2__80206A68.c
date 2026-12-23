/* lib/libs/nw4r_snd_snd_sound3dmanager_2__80206A68.c: __sinit_snd_Sound3DManager_cpp. Belongs to lib/libs/nw4r_snd_snd_sound3dmanager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 80206A68 size 0x48 proven: listed in the .ctors table at 80243414; static initialiser */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
void* __register_global_object(void* object, void* destructor, void* registration);
Sound3DEngine* __ct__Q34nw4r3snd13Sound3DEngineFv(Sound3DEngine* self);
void nw4r_snd_Sound3DEngine_dtor();
extern u32 lbl_80377F94[];  /* the default engine of all managers */
extern void* lbl_80377F88[]; /* its entry in the list of global objects */
}
/* Start-up code of this source file. Creates the shared 3D sound engine and registers its destructor. */
extern "C" void __sinit_snd_Sound3DManager_cpp(void) {
    __ct__Q34nw4r3snd13Sound3DEngineFv((Sound3DEngine*)lbl_80377F94);
    __register_global_object(lbl_80377F94, (void*)nw4r_snd_Sound3DEngine_dtor, lbl_80377F88);
}
