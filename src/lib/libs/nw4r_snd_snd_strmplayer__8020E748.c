/* lib/libs/nw4r_snd_snd_strmplayer__8020E748.c: nw4r_snd_StrmPlayer_SetupPlayer. Belongs to lib/libs/nw4r_snd_snd_strmplayer.c, kept apart because its declarations differ from its neighbours'. */
/* 8020E748 size 0x1F8 likely: vtable 802A33E8, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file */
#pragma cplusplus on
#include "wb/lib_r4g.h"
using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

/* Uses the values of the file header to set up the ring buffer: size and number of blocks and the first block
 * to load. Returns false when the file does not fit the buffers. */
extern "C" bool nw4r_snd_StrmPlayer_SetupPlayer(StrmPlayer* self) {
    u32 poolBlockSize = self->mBufferPool->GetBlockSize();

    int blockIndex = 0;
    u32 blockOffset = 0;
    int loopCount = 0;
    if (!self->CalcStartOffset(&blockIndex, &blockOffset, &loopCount)) {
        return false;
    }

    /* block numbers in the file */
    self->mLoopStartBlockIndex = self->mStrmInfo.loopStart / self->mStrmInfo.blockSamples;
    self->mLastBlockIndex = self->mStrmInfo.numBlocks - 1;
    self->mDataBlockSize = self->mStrmInfo.blockSize;
    if (self->mDataBlockSize > StrmPlayer::DATA_BLOCK_SIZE_MAX) {
        return false;
    }

    /* blocks that fit in the ring buffer */
    self->mBufferBlockCount = poolBlockSize / self->mDataBlockSize;
    if (self->mBufferBlockCount < StrmPlayer::DATA_BLOCK_COUNT_MIN) {
        return false;
    }
    if (self->mBufferBlockCount > StrmPlayer::DATA_BLOCK_COUNT_MAX) {
        self->mBufferBlockCount = StrmPlayer::DATA_BLOCK_COUNT_MAX;
    }

    /* one block is kept free */
    self->mBufferBlockCountBase = self->mBufferBlockCount - 1;
    self->mChangeNumBlocks = self->mBufferBlockCountBase;
    /* playing and loading begin at the same block */
    self->mPlayingDataBlockIndex = blockIndex;
    self->mLoadingDataBlockIndex = blockIndex;
    self->mLoadingBufferBlockIndex = 0;
    self->mPlayingBufferBlockIndex = 0;
    /* the whole file fits in the buffer, so nothing is loaded later */
    if (self->mNoRealtimeLoadFlag) {
        self->mLoadingBufferBlockCount = self->mStrmInfo.numBlocks;
    } else {
        self->mLoadingBufferBlockCount = self->CalcLoadingBufferBlockCount();
    }
    self->mPlayingBufferBlockCount = self->mLoadingBufferBlockCount;

    /* take the buffers, if that was not done yet */
    ut::InterruptState lock = ut::LockInterrupts();
    if (!self->hasStreamBuffers_) {
        if (!self->TakeStreamBuffers()) {
            lock.Unlock();
            return false;
        }
        self->hasStreamBuffers_ = true;
    }
    lock.Unlock();
    return true;
}
