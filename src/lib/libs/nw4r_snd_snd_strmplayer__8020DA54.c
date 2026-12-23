/* lib/libs/nw4r_snd_snd_strmplayer__8020DA54.c: nw4r_snd_StrmPlayer_Prepare. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020DA54 size 0xD8 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Opens the stream: stores file and start position and orders the header to be loaded in the background.
 * Everything else follows when the header is there. */
extern "C" bool nw4r_snd_StrmPlayer_Prepare(StrmPlayer* self, ut::FileStream* fileStream, StrmPlayer::StartOffsetType startType, int startOffset) {
    SoundThreadLock lock;

    self->mFileStream = fileStream;
    self->mStartOffsetType = startType;
    self->mStartOffset = startOffset;
    self->mTaskErrorFlag = false;
    self->mTaskCancelFlag = false;
    self->mLoadingDelayFlag = false;
    self->mActiveFlag = true;
    SoundThread::GetInstance().RegisterPlayerCallback(self);

    /* order to load the header */
    StrmPlayer::StrmHeaderLoadTask* task = &self->mStrmHeaderLoadTask;
    task->strmPlayer = self;
    task->fileStream = self->mFileStream;
    task->startOffsetType = self->mStartOffsetType;
    task->startOffset = self->mStartOffset;
    TaskManager::GetInstance().AppendTask(task, TaskManager::PRIORITY_MIDDLE);
    lock.Unlock();
    return true;
}
