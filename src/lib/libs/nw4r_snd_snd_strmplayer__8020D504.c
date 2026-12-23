/* lib/libs/nw4r_snd_snd_strmplayer__8020D504.c: nw4r_snd_StrmPlayer_ctor. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020D504 size 0xF8 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;


extern "C" {
void __construct_array(void* block, void* constructor, void* destructor, u32 size, u32 count);
void nw4r_snd_StrmPlayer_StrmDataLoadTask_dtor();
void __ct__Q54nw4r3snd6detail10StrmPlayer16StrmDataLoadTaskFv();
extern const void* const lbl_802A3448[]; /* virtual table of StrmPlayer::StrmHeaderLoadTask */
extern bool lbl_803B28C8;                /* sStaticInitFlag */
}
/* Constructor of a stream player. Prepares the task that loads the file header and the pool of tasks that load
 * data blocks. */
extern "C" StrmPlayer* nw4r_snd_StrmPlayer_ctor(StrmPlayer* self) {
    nw4r_snd_BasicPlayer_ctor(self);
    ut::LinkListNode* node = &self->mStrmDataLoadTaskList.mNode;
    SetVtable(self, nw4r_snd_StrmPlayer_vtable);
    InitNode(self->node);
    /* second function table */
    *reinterpret_cast<const void**>(reinterpret_cast<u8*>(self) + 0xD8) = nw4r_snd_StrmPlayer_vtable + 9;
    self->mSetupFlag = false;
    self->mActiveFlag = false;
    /* task for the header */
    InitNode(self->mStrmHeaderLoadTask.mTaskNode);
    self->mStrmHeaderLoadTask.mBusyFlag = false;
    SetVtable(&self->mStrmHeaderLoadTask, lbl_802A3448);
    self->mStrmHeaderLoadTask.strmPlayer = NULL;
    self->mStrmHeaderLoadTask.fileStream = NULL;
    self->mStrmHeaderLoadTask.startOffset = 0;
    /* list of data tasks that are running */
    self->mStrmDataLoadTaskList.mNode.mNext = NULL;
    self->mStrmDataLoadTaskList.mNode.mPrev = NULL;
    self->mStrmDataLoadTaskList.mSize = 0;
    node->mNext = node;
    node->mPrev = node;
    self->mStrmDataLoadTaskPool.mNext = NULL;
    __construct_array(self->mStrmDataLoadTaskArea, (void*)__ct__Q54nw4r3snd6detail10StrmPlayer16StrmDataLoadTaskFv,
                      (void*)nw4r_snd_StrmPlayer_StrmDataLoadTask_dtor, sizeof(StrmPlayer::StrmDataLoadTask), StrmPlayer::DATA_BLOCK_COUNT_MAX);
    self->mFileStream = NULL;
    /* one lock for the load buffer that all streams share; created only once */
    if (!lbl_803B28C8) {
        OSInitMutex(&lbl_80393640);
        lbl_803B28C8 = true;
    }
    self->mStrmDataLoadTaskPool.Create(self->mStrmDataLoadTaskArea, sizeof(self->mStrmDataLoadTaskArea));
    return self;
}
