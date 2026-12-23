/* lib/libs/nw4r_snd_snd_fxreverbhi_2_part2.c  0x801FF868-0x801FFB98. File name and borders are suggestions; see docs/regions/libs.md. */
#include "wb/libs.h"

void AXFXReverbHiExpShutdown(void *arg0);
void HookAlloc__Q44nw4r3snd6detail8AxfxImplFPPFUl_PvPPFPv_v(s32 arg0, s32 arg1, s32 arg2);
s32 RestoreAlloc__Q44nw4r3snd6detail8AxfxImplFPFUl_PvPFPv_v(s32 arg0, s32 arg1, s32 arg2);
void Shutdown__Q34nw4r3snd10FxReverbHiFv(void *arg0);

/* 801FF868 size 0x64 likely: vtable 802A2F20 slot order, AXFXReverbHi calls */
void Shutdown__Q34nw4r3snd10FxReverbHiFv(void *arg0) {
    s32 spC;
    s32 sp8;

    if ((s32) M2C_FIELD(arg0, u8 *, 0xC) != 0) {
        M2C_FIELD(arg0, u8 *, 0xC) = 0U;
        HookAlloc__Q44nw4r3snd6detail8AxfxImplFPPFUl_PvPPFPv_v((s32) (arg0 + 0x10), (s32) &spC, (s32) &sp8);
        AXFXReverbHiExpShutdown(arg0 + 0x44);
        RestoreAlloc__Q44nw4r3snd6detail8AxfxImplFPFUl_PvPFPv_v((s32) (arg0 + 0x10), spC, sp8);
    }
}

/* 801FF8CC size 0x2CC likely: vtable 802A2F20 slot order, AXFXReverbHi calls */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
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

/* Lets the system library's effects take their memory from our own heap. */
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

inline f32 AtLeast(f32 value, f32 min) { return value < min ? min : value; }
inline f32 Clamp(f32 value, f32 min, f32 max) { return value > max ? max : (value < min ? min : value); }

/* Changes the settings of the reverb. Values out of range are pulled back into it. Returns false if the memory
 * is too small or the system library refuses the settings.
 * Not finished: 29 of the 179 instructions differ, the size is right. */
bool FxReverbHi::SetParam(const detail::FxReverbHiParam& param) {
    detail::AllocHook oldAlloc;
    detail::FreeHook oldFree;
    f32 preDelayTimeMax;
    u32 heapSize;
    bool needsNewMemory;
    u32 memSize;
    s32 result;

    mParam = param;

    preDelayTimeMax = AtLeast(param.preDelayTimeMax, 0.0f);
    /* The length of the delay decides how much memory the reverb uses. */
    needsNewMemory = preDelayTimeMax != mAxfxParam.preDelayTimeMax;

    /* Hand the values to the system library, most of them between 0 and 1. */
    mAxfxParam.earlyMode = param.earlyMode;
    mAxfxParam.preDelayTimeMax = preDelayTimeMax;
    mAxfxParam.preDelayTime = Clamp(param.preDelayTime, 0.0f, param.preDelayTimeMax);
    mAxfxParam.fusedMode = param.fusedMode;
    mAxfxParam.fusedTime = AtLeast(param.fusedTime, 0.0f);
    mAxfxParam.coloration = Clamp(param.coloration, 0.0f, 1.0f);
    mAxfxParam.damping = Clamp(param.damping, 0.0f, 1.0f);
    mAxfxParam.crossTalk = Clamp(param.crossTalk, 0.0f, 1.0f);
    mAxfxParam.earlyGain = Clamp(param.earlyGain, 0.0f, 1.0f);
    mAxfxParam.fusedGain = Clamp(param.fusedGain, 0.0f, 1.0f);
    heapSize = 0;
    mAxfxParam.busIn = 0;
    mAxfxParam.busOut = 0;
    mAxfxParam.outGain = Clamp(param.outGain, 0.0f, 1.0f);
    mAxfxParam.sendGain = 0.0f;
    heapSize = 0;

    /* Not started yet: the settings are used later. */
    if (!mActive) {
        return true;
    }
    /* The memory must be large enough for the new settings. */
    memSize = GetRequiredMemSize();
    if (mImpl.mHeap == NULL) {
    } else {
        heapSize = static_cast<u8*>(mImpl.mHeap->end) - reinterpret_cast<u8*>(mImpl.mHeap);
    }
    if (memSize > heapSize) {
        return false;
    }

    /* A new delay length means new memory, taken from our own heap. Otherwise only the values change. */
    if (needsNewMemory) {
        mImpl.HookAlloc(&oldAlloc, &oldFree);
        result = AXFXReverbHiExpSettings(&mAxfxParam);
        mImpl.RestoreAlloc(oldAlloc, oldFree);
    } else {
        result = AXFXReverbHiExpSettingsUpdate(&mAxfxParam);
    }
    return result != 0;
}

} // namespace snd
} // namespace nw4r
#endif
