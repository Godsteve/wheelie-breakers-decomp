/* lib/libs/nw4r_snd_snd_strmplayer__8020D6AC.c: nw4r_snd_StrmPlayer_dtor. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020D6AC size 0x100 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
void __destroy_arr(void* block, void* destructor, u32 size, u32 count);
void nw4r_snd_StrmPlayer_StrmDataLoadTask_dtor();
}
extern "C" {
void __dt__Q44nw4r3snd6detail4TaskFv(Task* self, int inCharge);
}
/* Destructor of a stream player. Stops the stream and destroys its load tasks. */
extern "C" StrmPlayer* nw4r_snd_StrmPlayer_dtor(StrmPlayer* self, int inCharge) {
    if (self != NULL) {
        SetVtable(self, nw4r_snd_StrmPlayer_vtable);
        *reinterpret_cast<const void**>(reinterpret_cast<u8*>(self) + 0xD8) = nw4r_snd_StrmPlayer_vtable + 9;
        self->ShutdownInline();
        __destroy_arr(self->mStrmDataLoadTaskArea, (void*)nw4r_snd_StrmPlayer_StrmDataLoadTask_dtor, sizeof(StrmPlayer::StrmDataLoadTask),
                      StrmPlayer::DATA_BLOCK_COUNT_MAX);
        typedef StrmPlayer::StrmDataLoadTaskList StrmDataLoadTaskList;
        self->mStrmDataLoadTaskList.~StrmDataLoadTaskList();
        if (&self->mStrmHeaderLoadTask != NULL) {
            __dt__Q44nw4r3snd6detail4TaskFv(&self->mStrmHeaderLoadTask, 0);
        }
        if (inCharge > 0) {
            operator delete(self);
        }
    }
    return self;
}
