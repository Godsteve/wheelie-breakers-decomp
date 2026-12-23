/* lib/libs/nw4r_snd_snd_frameheap_2__801FF480.c: LoadState__Q44nw4r3snd6detail9FrameHeapFi. Belongs to lib/libs/nw4r_snd_snd_frameheap_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FF480 size 0x224 likely: MEM frame heap with dispose blocks, object order */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
/* The shared header only knows the outside of this class; the full one follows below. */
#define FrameHeap FrameHeapOutside
#include "wb/lib_r4g.h"
#undef FrameHeap

extern "C" {
void* MEMCreateFrmHeapEx(void* start, u32 size, u16 options);
void MEMDestroyFrmHeap(void* heap);
void* MEMAllocFromFrmHeapEx(void* heap, u32 size, s32 align);
void MEMFreeToFrmHeap(void* heap, int mode);
BOOL MEMRecordStateForFrmHeap(void* heap, u32 tag);
BOOL MEMFreeByStateToFrmHeap(void* heap, u32 tag);
}

#define FREE_ALL 3          /* from both ends of the heap */

namespace nw4r {
namespace snd {
namespace detail {

/* A heap that is filled like a stack. It can remember its state and go back to
   it later. Every state opens a new section, and each block may bring a
   function that is told when the block goes away. */
class FrameHeap {
public:
    typedef void (*FreeCallback)(void* buffer, ulong size, void* arg);

    ~FrameHeap();
    bool Create(void* buffer, ulong size);
    void Destroy();
    void Clear();
    void* Alloc(ulong size, FreeCallback callback, void* arg);
    void LoadState(int level);

private:
    enum { BLOCK_HEADER_SIZE = 32, BLOCK_ALIGN = 32 };

    struct Block {
        Block(void* buffer, u32 size, FreeCallback callback, void* arg)
            : mBuffer(buffer), mSize(size), mCallback(callback), mArg(arg) {}
        ~Block() {
            if (mCallback != NULL) {
                mCallback(mBuffer, mSize, mArg);
            }
        }

        ut::LinkListNode mLink;     // 0x00
        void* mBuffer;              // 0x08
        u32 mSize;                  // 0x0C
        FreeCallback mCallback;     // 0x10
        void* mArg;                 // 0x14
    };
    typedef ut::LinkList<Block, 0> BlockList;

    struct Section {
        /* The newest block goes first. */
        ~Section() {
            BlockList::Iterator it = mBlocks.GetEndIter();
            while (it != mBlocks.GetBeginIter()) {
                --it;
                it->~Block();
            }
        }

        void AppendBlock(Block* block) { mBlocks.PushBack(block); }

        ut::LinkListNode mLink;     // 0x00
        BlockList mBlocks;          // 0x08
    };
    typedef ut::LinkList<Section, 0> SectionList;

    bool IsValid() const { return mHeap != NULL; }

    /* Opens a new section on top of the heap. */
    bool NewSection() {
        void* buffer = MEMAllocFromFrmHeapEx(mHeap, sizeof(Section), 4);
        if (buffer == NULL) {
            return false;
        }
        mSections.PushBack(new (buffer) Section);
        return true;
    }

    /* Ends the newest section together with all of its blocks. */
    void CloseSection() {
        Section& section = mSections.GetBack();
        section.~Section();
        mSections.Erase(&section);
    }

    /* Ends all sections, the newest first. */
    void CloseAllSections() {
        while (!mSections.IsEmpty()) {
            CloseSection();
        }
    }

    void* mHeap;                    // 0x0
    SectionList mSections;          // 0x4
};

/* Empties the heap, so that only the first section is left. */
inline void FrameHeap::Clear() {
    CloseAllSections();
    MEMFreeToFrmHeap(mHeap, FREE_ALL);
    NewSection();
}

/* Goes back to an earlier state. Everything that was allocated since then is lost. */
void FrameHeap::LoadState(int level) {
    if (level == 0) {
        Clear();
        return;
    }

    while (level < static_cast<int>(mSections.GetSize())) {
        CloseSection();
    }

    /* Going back removes the mark, so it is set again for the next time. */
    MEMFreeByStateToFrmHeap(mHeap, level);
    MEMRecordStateForFrmHeap(mHeap, mSections.GetSize());
    NewSection();
}

} // namespace detail
} // namespace snd
} // namespace nw4r
