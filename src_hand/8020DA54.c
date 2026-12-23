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
