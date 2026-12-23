/* lib/libs/nw4r_snd_snd_fxreverbhi_2__801FF7B4.c: StartUp__Q34nw4r3snd10FxReverbHiFv. Belongs to lib/libs/nw4r_snd_snd_fxreverbhi_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801FF7B4 size 0xB4 likely: vtable 802A2F20 slot order, AXFXReverbHi calls */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
typedef unsigned long ulong;     /* the library's own 32-bit type; it is part of the symbol names */

/* The system library's reverb. Only the settings are named. */
struct AXFX_REVERBHI_EXP {
    u8 state[0x110];
    int earlyMode;          // 0x110
    f32 preDelayTimeMax;    // 0x114
    f32 preDelayTime;       // 0x118
    int fusedMode;          // 0x11C
    f32 fusedTime;          // 0x120
    f32 coloration;         // 0x124
    f32 damping;            // 0x128
    f32 crossTalk;          // 0x12C
    f32 earlyGain;          // 0x130
    f32 fusedGain;          // 0x134
    void* busIn;            // 0x138
    void* busOut;           // 0x13C
    f32 outGain;            // 0x140
    f32 sendGain;           // 0x144
};

/* Start of every heap of the system library. */
struct HeapHead {
    u8 unk00[0x1C];
    void* end;              // 0x1C
};

extern "C" {
u32 AXFXReverbHiExpGetMemSize(AXFX_REVERBHI_EXP* reverb);
s32 AXFXReverbHiExpInit(AXFX_REVERBHI_EXP* reverb);
s32 AXFXReverbHiExpSettings(AXFX_REVERBHI_EXP* reverb);
s32 AXFXReverbHiExpSettingsUpdate(AXFX_REVERBHI_EXP* reverb);
extern const void* const nw4r_snd_FxReverbHi_vtable[];
}

namespace nw4r {
namespace snd {
namespace detail {
typedef void* (*AllocHook)(ulong size);
typedef void (*FreeHook)(void* block);

/* Lets the system library's effects take their memory from the sound library's heap. */
class AxfxImpl {
public:
    enum { HEAP_SIZE_MIN = 0x68 };      /* what the heap needs for itself */

    AxfxImpl() : mHeap(NULL), mAllocCount(0) {}
    void HookAlloc(AllocHook* alloc, FreeHook* free);
    void RestoreAlloc(AllocHook alloc, FreeHook free);

    u32 GetHeapTotalSize() const {
        if (mHeap == NULL) {
            return 0;
        }
        return static_cast<u8*>(mHeap->end) - reinterpret_cast<u8*>(mHeap);
    }

    HeapHead* mHeap;        // 0x0
    u32 mAllocCount;        // 0x4
};

struct FxReverbHiParam {
    FxReverbHiParam()
        : preDelayTime(0.02f), fusedTime(3.0f), coloration(0.6f), damping(0.4f), crossTalk(0.1f), outGain(1.0f),
          earlyMode(5), preDelayTimeMax(0.02f), fusedMode(0), earlyGain(0.0f), fusedGain(1.0f) {}

    f32 preDelayTime;       // 0x00: seconds before the first echo
    f32 fusedTime;          // 0x04: seconds until the echoes have died away
    f32 coloration;         // 0x08
    f32 damping;            // 0x0C
    f32 crossTalk;          // 0x10
    f32 outGain;            // 0x14
    int earlyMode;          // 0x18
    f32 preDelayTimeMax;    // 0x1C
    int fusedMode;          // 0x20
    f32 earlyGain;          // 0x24
    f32 fusedGain;          // 0x28
};
} // namespace detail

/* Common part of all effects. The list links belong to the sound bus. */
class FxBase {
public:
    FxBase(const void* virtualTable) : mNextFx(NULL), mPrevFx(NULL) { mVirtualTable = virtualTable; }

    const void* mVirtualTable;          // 0x000
    void* mNextFx;                      // 0x004
    void* mPrevFx;                      // 0x008
};

/* Reverb of high quality, one of the effects a game can attach to a sound bus. */
class FxReverbHi : public FxBase {
public:
    FxReverbHi();
    bool StartUp();
    bool SetParam(const detail::FxReverbHiParam& param);

    u32 GetRequiredMemSize() {
        return (AXFXReverbHiExpGetMemSize(&mAxfxParam) + detail::AxfxImpl::HEAP_SIZE_MIN + 31) & ~31;
    }

    bool mActive;                       // 0x00C
    detail::AxfxImpl mImpl;             // 0x010
    detail::FxReverbHiParam mParam;     // 0x018
    AXFX_REVERBHI_EXP mAxfxParam;       // 0x044
};

/* Starts the effect. The work memory must have been handed over before. */
bool FxReverbHi::StartUp() {
    detail::AllocHook oldAlloc;
    detail::FreeHook oldFree;
    s32 result;
    u32 memSize = GetRequiredMemSize();

    if (memSize > mImpl.GetHeapTotalSize()) {
        return false;
    }

    mImpl.HookAlloc(&oldAlloc, &oldFree);
    result = AXFXReverbHiExpInit(&mAxfxParam);
    mImpl.RestoreAlloc(oldAlloc, oldFree);

    AXFXReverbHiExpGetMemSize(&mAxfxParam);     /* the result is not used */
    mActive = true;
    return result != 0;
}

} // namespace snd
} // namespace nw4r
