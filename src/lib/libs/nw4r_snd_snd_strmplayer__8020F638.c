/* lib/libs/nw4r_snd_snd_strmplayer__8020F638.c: nw4r_snd_StrmPlayer_UpdateLoadingBlockIndex. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020F638 size 0x22C likely: vtable 802A33E8, object order */
#include "wb/libs.h"

s32 OSDisableInterrupts(void);
/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Orders the next block of the file to be loaded into the ring buffer and moves the load position on. At the
 * end of the data it goes back to the loop start or stops loading. */
extern "C" void nw4r_snd_StrmPlayer_UpdateLoadingBlockIndex(StrmPlayer* self) {
    self->mLoadTaskCount++;
    if (self->mLoadFinishFlag) {
        return;
    }

    /* the last block has its own size */
    u32 blockSize = self->mLoadingDataBlockIndex < static_cast<int>(self->mStrmInfo.numBlocks - 1) ? self->mStrmInfo.blockSize : self->mStrmInfo.lastBlockPaddedSize;
    u32 loadSize = self->mStrmInfo.blockHeaderOffset + blockSize * self->mChannelCount;
    /* position in the file: every block holds all channels, one after the other */
    s32 loadOffset = self->mStrmInfo.dataOffset + self->mLoadingDataBlockIndex * (self->mStrmInfo.blockHeaderOffset + self->mStrmInfo.blockSize * self->mStrmInfo.numChannels);

    bool needUpdateAdpcmLoop = false;
    /* first block of the buffer: its decoder values are needed later */
    if (self->mLoadingBufferBlockIndex == 0 && self->mStrmInfo.format == StrmPlayer::FORMAT_ADPCM) {
        needUpdateAdpcmLoop = true;
    }

    /* the order for the task thread */
    StrmPlayer::StrmDataLoadTask* task = self->mStrmDataLoadTaskPool.Alloc();
    task->strmPlayer = self;
    task->fileStream = self->mFileStream;
    task->size = loadSize;
    task->offset = loadOffset;
    task->blockSize = blockSize;
    task->bufferBlockIndex = self->mLoadingBufferBlockIndex;
    task->needUpdateAdpcmLoop = needUpdateAdpcmLoop;

    BOOL level = OSDisableInterrupts();
    self->mStrmDataLoadTaskList.PushBack(task);
    /* a stream that is playing cannot wait */
    TaskManager::TaskPriority priority = self->mStartedFlag ? TaskManager::PRIORITY_HIGH : TaskManager::PRIORITY_MIDDLE;
    TaskManager::GetInstance().AppendTask(task, priority);

    /* next block in the file */
    self->mLoadingDataBlockIndex++;
    if (self->mLoadingDataBlockIndex > self->mLastBlockIndex) {
        if (self->mStrmInfo.loopFlag) {
            self->mLoadingDataBlockIndex = self->mLoopStartBlockIndex;
        } else {
            self->mLoadFinishFlag = true;
            OSRestoreInterrupts(level);
            return;
        }
    }

    /* next block in the buffer */
    self->mLoadingBufferBlockIndex++;
    if (self->mLoadingBufferBlockIndex >= self->mLoadingBufferBlockCount) {
        self->mLoadingBufferBlockIndex = 0;
        self->mLoadingBufferBlockCount = self->CalcLoadingBufferBlockCount();
    }
    OSRestoreInterrupts(level);
}
