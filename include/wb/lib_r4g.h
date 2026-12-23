/* C++ classes of the NW4R sound library (nw4r/snd) as they are laid out in this game.
 * Based on the class declarations of doldecomp/ogws (CC0), offsets corrected from the disassembly.
 * Functions whose symbol is not a C++ name are declared extern "C" and wrapped by an inline member of the same name.
 * Use:  #pragma cplusplus on
 *       #include "wb/lib_r4g.h"
 */
#ifndef WB_LIB_R4G_H
#define WB_LIB_R4G_H
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
#pragma fp_contract off
#pragma use_lmw_stmw off
#include "types.h"
#define offsetof(T, m) ((u32)&((T*)0)->m)
typedef int BOOL;
typedef unsigned long ulong; /* the library's u32 is unsigned long: matters only for C++ symbol names */

extern "C" {
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
struct OSMutex { u8 unk0[0x18]; };
void OSInitMutex(OSMutex* mutex);
void OSLockMutex(OSMutex* mutex);
void OSUnlockMutex(OSMutex* mutex);
void* memcpy(void* dst, const void* src, u32 size);
void* memset(void* dst, int value, u32 size);
}
inline void* operator new(unsigned long, void* p) { return p; }

/* ------------------------------------------------------------------ nw4r::ut */
namespace nw4r {
namespace ut {
template <typename T> inline T Max(T a, T b) { return (a < b) ? b : a; }
template <typename T> inline T Min(T a, T b) { return (a > b) ? b : a; }
template <typename T> inline T Abs(T x) { return x < 0 ? -x : x; }
template <typename T> inline T Clamp(T value, T min, T max) { return value > max ? max : (value < min ? min : value); }
inline const void* AddOffsetToPtr(const void* p, u32 ofs) { return (const void*)((u32)p + ofs); }
inline void* AddOffsetToPtr(void* p, u32 ofs) { return (void*)((u32)p + ofs); }
/* end of a block of memory of 'size' bytes at p, rounded up to 4 bytes */
inline void* GetBlockEnd(const void* p, u32 size) { return (void*)((size + (u32)p + 3) & ~3); }
inline s32 ComparePtr(const void* a, const void* b) { return (s32)((u32)a - (u32)b); }
inline u32 RoundUp(u32 value, u32 alignment) { return (value + alignment - 1) & ~(alignment - 1); }
inline void* RoundUp(void* p, u32 alignment) { return (void*)(((u32)p + alignment - 1) & ~(alignment - 1)); }

class NonCopyable {
protected:
    NonCopyable() {}
    ~NonCopyable() {}
private:
    NonCopyable(const NonCopyable&);
    NonCopyable& operator=(const NonCopyable&);
};


/* Interrupt lock of ut::AutoInterruptLock with an explicit end. The library uses a destructor, but it was
 * compiled without exceptions; with exceptions on a destructor would keep the state in memory. */
inline BOOL DisableInterrupts() { return OSDisableInterrupts(); }
class InterruptLock {
public:
    InterruptLock() : mOldState(DisableInterrupts()) {}
    void Unlock() { OSRestoreInterrupts(mOldState); }
private:
    BOOL mOldState;
};
/* the same as a value: the state before the interrupts were disabled */
struct InterruptState {
    BOOL enabled;
    void Unlock() { OSRestoreInterrupts(enabled); }
};
inline InterruptState LockInterrupts() {
    InterruptState state;
    state.enabled = OSDisableInterrupts();
    return state;
}
/* the same, with the state passed through a local variable: the optimizer numbers the variables in another order */
class LocalInterruptLock {
public:
    LocalInterruptLock() {
        BOOL enabled = OSDisableInterrupts();
        mOldState = enabled;
    }
    void Unlock() {
        BOOL enabled = mOldState;
        OSRestoreInterrupts(enabled);
    }
private:
    BOOL mOldState;
};
class AutoInterruptLock { /* the library's own form */
public:
    AutoInterruptLock() : mOldState(OSDisableInterrupts()) {}
    ~AutoInterruptLock() { OSRestoreInterrupts(mOldState); }
private:
    BOOL mOldState;
};
/* the same for ut::detail::AutoLock<OSMutex> */
class AutoMutexLock {
public:
    AutoMutexLock(OSMutex& mutex) : mMutex(mutex) { OSLockMutex(&mMutex); }
    ~AutoMutexLock() { OSUnlockMutex(&mMutex); }
private:
    OSMutex& mMutex;
};
struct HeldMutex {
    OSMutex* mutex;
    void Unlock() {
        OSUnlockMutex(mutex);
    }
};
inline HeldMutex LockMutex(OSMutex& mutex) {
    HeldMutex held;
    held.mutex = &mutex;
    OSLockMutex(held.mutex);
    return held;
}
class MutexLock {
public:
    MutexLock(OSMutex& mutex) : mMutex(mutex) { OSLockMutex(&mMutex); }
    void Unlock() { OSUnlockMutex(&mMutex); }
private:
    OSMutex& mMutex;
};

namespace detail { class LinkListImpl; }
class LinkListNode : private NonCopyable {
public:
    LinkListNode() : mNext(NULL), mPrev(NULL) {}
    LinkListNode* GetNext() const { return mNext; }
    LinkListNode* GetPrev() const { return mPrev; }
    LinkListNode* mNext;
    LinkListNode* mPrev;
};
namespace detail {
class LinkListImpl : private NonCopyable {
public:
    class ConstIterator;
    class Iterator {
    public:
        Iterator() : mNode(NULL) {}
        explicit Iterator(LinkListNode* node) : mNode(node) {}
        Iterator& operator++() { mNode = mNode->GetNext(); return *this; }
        Iterator& operator--() { mNode = mNode->GetPrev(); return *this; }
        LinkListNode* operator->() const { return mNode; }
        friend bool operator==(LinkListImpl::Iterator lhs, LinkListImpl::Iterator rhs) { return lhs.mNode == rhs.mNode; }
        LinkListNode* mNode;
    };
    class ConstIterator {
    public:
        explicit ConstIterator(Iterator it) : mNode(it.mNode) {}
        ConstIterator& operator++() { mNode = mNode->GetNext(); return *this; }
        ConstIterator& operator--() { mNode = mNode->GetPrev(); return *this; }
        const LinkListNode* operator->() const { return mNode; }
        friend bool operator==(LinkListImpl::ConstIterator lhs, LinkListImpl::ConstIterator rhs) { return lhs.mNode == rhs.mNode; }
        LinkListNode* mNode;
    };
    static Iterator GetIteratorFromPointer(LinkListNode* node) { return Iterator(node); }
    LinkListImpl() { Initialize_(); }
    ~LinkListImpl();
    Iterator GetBeginIter() { return Iterator(mNode.GetNext()); }
    Iterator GetEndIter() { return Iterator(&mNode); }
    Iterator Insert(Iterator it, LinkListNode* node);
    Iterator Erase(Iterator it);
    Iterator Erase(LinkListNode* node);
    u32 GetSize() const { return mSize; }
    bool IsEmpty() const { return mSize == 0; }
    void PopFront() { Erase(GetBeginIter()); }
    void PopBack() { Erase(--GetEndIter()); }
    void Clear();
    void Initialize_() { mSize = 0; mNode.mNext = &mNode; mNode.mPrev = &mNode; }
    u32 mSize;          // 0x0
    LinkListNode mNode; // 0x4
};
template <typename TIter> class ReverseIterator {
public:
    explicit ReverseIterator(TIter it) : mCurrent(it) {}
    TIter GetBase() const { return mCurrent; }
    ReverseIterator& operator++() { --mCurrent; return *this; }
    const typename TIter::TElem* operator->() const { return &this->operator*(); }
    typename TIter::TElem& operator*() const { TIter it = mCurrent; return *--it; }
    friend bool operator==(const ReverseIterator& lhs, const ReverseIterator& rhs) { return lhs.mCurrent == rhs.mCurrent; }
    friend bool operator!=(const ReverseIterator& lhs, const ReverseIterator& rhs) { return !(lhs.mCurrent == rhs.mCurrent); }
private:
    TIter mCurrent;
};
} // namespace detail

template <typename T, int Ofs> class LinkList : public detail::LinkListImpl {
public:
    class ConstIterator;
    class Iterator {
    public:
        typedef T TElem;
        Iterator() : mIterator(NULL) {}
        explicit Iterator(LinkListImpl::Iterator it) : mIterator(it) {}
        Iterator& operator++() { ++mIterator; return *this; }
        Iterator& operator--() { --mIterator; return *this; }
        Iterator operator++(int) { Iterator ret = *this; ++*this; return ret; }
        T* operator->() const { return GetPointerFromNode(mIterator.operator->()); }
        T& operator*() const { return *this->operator->(); }
        friend bool operator==(Iterator lhs, Iterator rhs) { return lhs.mIterator == rhs.mIterator; }
        friend bool operator!=(Iterator lhs, Iterator rhs) { return !(lhs == rhs); }
        LinkListImpl::Iterator mIterator;
    };
    class ConstIterator {
    public:
        typedef T TElem;
        explicit ConstIterator(LinkListImpl::Iterator it) : mIterator(it) {}
        explicit ConstIterator(Iterator it) : mIterator(it.mIterator) {}
        ConstIterator& operator++() { ++mIterator; return *this; }
        ConstIterator& operator--() { --mIterator; return *this; }
        ConstIterator operator++(int) { ConstIterator ret = *this; ++*this; return ret; }
        const T* operator->() const { return GetPointerFromNode(mIterator.operator->()); }
        const T& operator*() const { return *this->operator->(); }
        friend bool operator==(ConstIterator lhs, ConstIterator rhs) { return lhs.mIterator == rhs.mIterator; }
        friend bool operator!=(ConstIterator lhs, ConstIterator rhs) { return !(lhs == rhs); }
        LinkListImpl::ConstIterator mIterator;
    };
    typedef detail::ReverseIterator<Iterator> RevIterator;
    typedef detail::ReverseIterator<ConstIterator> ConstRevIterator;

    LinkList() {}
    Iterator GetBeginIter() { return Iterator(LinkListImpl::GetBeginIter()); }
    ConstIterator GetBeginIter() const { return ConstIterator(const_cast<LinkList*>(this)->GetBeginIter()); }
    RevIterator GetBeginReverseIter() { return RevIterator(GetBeginIter()); }
    Iterator GetEndIter() { return Iterator(LinkListImpl::GetEndIter()); }
    ConstIterator GetEndIter() const { return ConstIterator(const_cast<LinkList*>(this)->GetEndIter()); }
    RevIterator GetEndReverseIter() { return RevIterator(GetEndIter()); }
    Iterator Insert(Iterator it, T* elem) { return Iterator(LinkListImpl::Insert(it.mIterator, GetNodeFromPointer(elem))); }
    Iterator Erase(T* elem) { return Iterator(LinkListImpl::Erase(GetNodeFromPointer(elem))); }
    Iterator Erase(Iterator it) { return Iterator(LinkListImpl::Erase(it.mIterator)); }
    void PushBack(T* elem) { Insert(GetEndIter(), elem); }
    T& GetFront() { return *GetBeginIter(); }
    const T& GetFront() const { return *GetBeginIter(); }
    T& GetBack() { return *--GetEndIter(); }
    static Iterator GetIteratorFromPointer(T* elem) { return GetIteratorFromPointer(GetNodeFromPointer(elem)); }
    static Iterator GetIteratorFromPointer(LinkListNode* node) { return Iterator(LinkListImpl::GetIteratorFromPointer(node)); }
    static LinkListNode* GetNodeFromPointer(T* elem) { return reinterpret_cast<LinkListNode*>(reinterpret_cast<char*>(elem) + Ofs); }
    static T* GetPointerFromNode(LinkListNode* node) { return reinterpret_cast<T*>(reinterpret_cast<char*>(node) - Ofs); }
    static const T* GetPointerFromNode(const LinkListNode* node) { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(node) - Ofs); }
};
} // namespace ut
} // namespace nw4r

/* ------------------------------------------------------------------ AX */
struct AXPBADDR { u16 loopFlag, format, loopAddressHi, loopAddressLo, endAddressHi, endAddressLo, currentAddressHi, currentAddressLo; };
struct AXPBADPCM { u16 a[8][2]; u16 gain, pred_scale, yn1, yn2; };
struct AXPBADPCMLOOP { u16 loop_pred_scale, loop_yn1, loop_yn2; };
struct AXPBVE { u16 currentVolume; s16 currentDelta; };
struct AXPBSRC { u16 ratioHi, ratioLo, currentAddressFrac, last_samples[4]; };
struct AXPBITD { u16 flag, bufferHi, bufferLo, shiftL, shiftR, targetShiftL, targetShiftR; };
struct AXPBDPOP { s16 aL, aAuxAL, aAuxBL, aAuxCL, aR, aAuxAR, aAuxBR, aAuxCR, aS, aAuxAS, aAuxBS, aAuxCS; };
typedef struct _AXPBMIX {
    u16 vL, vDeltaL, vR, vDeltaR;
    u16 vAuxAL, vDeltaAuxAL, vAuxAR, vDeltaAuxAR;
    u16 vAuxBL, vDeltaAuxBL, vAuxBR, vDeltaAuxBR;
    u16 vAuxCL, vDeltaAuxCL, vAuxCR, vDeltaAuxCR;
    u16 vS, vDeltaS, vAuxAS, vDeltaAuxAS, vAuxBS, vDeltaAuxBS, vAuxCS, vDeltaAuxCS;
} AXPBMIX;
struct AXPBLPF { u16 on, yn1, a0, b0; };
struct AXPBBIQUAD { u16 on, xn1, xn2, yn1, yn2, b0, b1, b2, a1, a2; };
struct AXPB {
    u16 nextHi, nextLo, currHi, currLo; // 0x0
    u16 srcSelect, coefSelect;          // 0x8
    u32 mixerCtrl;                      // 0xC
    u16 state, type;                    // 0x10
    AXPBMIX mix;                        // 0x14
    AXPBITD itd;                        // 0x44
    AXPBDPOP dpop;                      // 0x52
    AXPBVE ve;                          // 0x6A
    AXPBADDR addr;                      // 0x6E
    AXPBADPCM adpcm;                    // 0x7E
    AXPBSRC src;                        // 0xA6
    AXPBADPCMLOOP adpcmLoop;            // 0xB4
    AXPBLPF lpf;                        // 0xBA
    AXPBBIQUAD biquad;                  // 0xC2
    u16 remote;                         // 0xD6
};
enum {
    AX_PBSYNC_SELECT = (1 << 0), AX_PBSYNC_MIXER_CTRL = (1 << 1), AX_PBSYNC_STATE = (1 << 2), AX_PBSYNC_TYPE = (1 << 3),
    AX_PBSYNC_MIX = (1 << 4), AX_PBSYNC_VE = (1 << 8), AX_PBSYNC_VE_DELTA = (1 << 9), AX_PBSYNC_ADDR = (1 << 10),
    AX_PBSYNC_LOOP_FLAG = (1 << 11), AX_PBSYNC_LOOP_ADDR = (1 << 12), AX_PBSYNC_END_ADDR = (1 << 13), AX_PBSYNC_CURR_ADDR = (1 << 14),
    AX_PBSYNC_ADPCM = (1 << 15), AX_PBSYNC_SRC = (1 << 16), AX_PBSYNC_SRC_RATIO = (1 << 17), AX_PBSYNC_ADPCM_LOOP = (1 << 18),
    AX_PBSYNC_LPF = (1 << 19), AX_PBSYNC_REMOTE = (1 << 23)
};
#define AX_SAMPLES_PER_FRAME 96
#define AX_SAMPLE_RATE 32000
#define AX_ADPCM_SAMPLES_PER_FRAME 14
#define AX_ADPCM_NIBBLES_PER_FRAME 16
#define AX_ADPCM_BYTES_PER_FRAME 8
inline void* OSCachedToPhysical(const void* p) { return (void*)((u32)p + 0x80000000); }
struct AXVPB {
    void* next;       // 0x0
    void* prev;       // 0x4
    void* next1;      // 0x8
    u32 priority;     // 0xC
    void* callback;   // 0x10
    u32 userContext;  // 0x14
    u32 index;        // 0x18
    u32 sync;         // 0x1C
    u32 depop;        // 0x20
    void* itdBuffer;  // 0x24
    AXPB pb;          // 0x28 (state at 0x38)
};
extern "C" {
void AXSetVoiceState(AXVPB* vpb, u16 state);
void AXSetVoicePriority(AXVPB* vpb, u32 priority);
void AXSetVoiceAddr(AXVPB* vpb, AXPBADDR* addr);
}
#define AX_VOICE_STOP 0
#define AX_VOICE_RUN 1
#define AX_PRIORITY_MAX 31
#define WPAD_MAX_CONTROLLERS 4

namespace nw4r {
namespace snd {

static const int CHANNEL_MIN = 1;
static const int CHANNEL_MAX = 2;
static const int REMOTE_FILTER_MAX = 127;
enum OutputLineFlag { OUTPUT_LINE_MAIN = (1 << 0), OUTPUT_LINE_REMOTE_N = (1 << 1) };
enum AuxBus { AUX_A, AUX_B, AUX_C, AUX_BUS_NUM };
enum OutputMode { OUTPUT_MODE_STEREO, OUTPUT_MODE_SURROUND, OUTPUT_MODE_DPL2, OUTPUT_MODE_MONO };
enum SampleFormat { SAMPLE_FORMAT_PCM_S32, SAMPLE_FORMAT_PCM_S16, SAMPLE_FORMAT_PCM_S8, SAMPLE_FORMAT_DSP_ADPCM };
enum PanMode { PAN_MODE_DUAL, PAN_MODE_BALANCE };
enum PanCurve {
    PAN_CURVE_SQRT, PAN_CURVE_SQRT_0DB, PAN_CURVE_SQRT_0DB_CLAMP,
    PAN_CURVE_SINCOS, PAN_CURVE_SINCOS_0DB, PAN_CURVE_SINCOS_0DB_CLAMP,
    PAN_CURVE_LINEAR, PAN_CURVE_LINEAR_0DB, PAN_CURVE_LINEAR_0DB_CLAMP
};
struct VoiceOutParam {
    f32 volume;      // 0x0
    f32 pitch;       // 0x4
    f32 pan;         // 0x8
    f32 surroundPan; // 0xC
    f32 fxSend;      // 0x10
    f32 lpf;         // 0x14
    VoiceOutParam() : volume(1.0f), pitch(1.0f), pan(0.0f), surroundPan(0.0f), fxSend(0.0f), lpf(0.0f) {}
};

struct AdpcmParam { u16 coef[16]; u16 gain, pred_scale, yn1, yn2; };

namespace detail {

struct AdpcmLoopParam { u16 loop_pred_scale, loop_yn1, loop_yn2; };
struct AdpcmInfo { AdpcmParam param; AdpcmLoopParam loopParam; u16 pad2E; };
struct ChannelParam {
    void* dataAddr;     // 0x0
    AdpcmInfo adpcmInfo; // 0x4
};
struct WaveData {
    SampleFormat sampleFormat; // 0x0
    bool loopFlag;             // 0x4
    int channelCount;          // 0x8
    int sampleRate;            // 0xC
    u32 loopStart;             // 0x10
    u32 loopEnd;               // 0x14
    ChannelParam channelParam[CHANNEL_MAX]; // 0x18
};

class DisposeCallback {
public:
    ut::LinkListNode mDisposeCallbackLink; // 0x0
    virtual ~DisposeCallback() {}
    virtual void InvalidateData(const void* start, const void* end) = 0;
    virtual void InvalidateWaveData(const void* start, const void* end) = 0;
};
class DisposeCallbackManager {
public:
    static DisposeCallbackManager& GetInstance();
    void RegisterDisposeCallback(DisposeCallback* callback);
    void UnregisterDisposeCallback(DisposeCallback* callback);
};

class AxManager {
public:
    void* GetZeroBufferAddress();
    static AxManager& GetInstance();
    f32 GetOutputVolume() const;
    OutputMode GetOutputMode();
    void Init();
    static void AxCallbackFunc();
    OutputMode mOutputMode;                 // 0x0
    void* mZeroBufferAddress;               // 0x4
    ut::detail::LinkListImpl mCallbackList; // 0x8
    void (*mNextAxRegisterCallback)();      // 0x14
    bool mInitialized;                      // 0x18
    u8 unk19[0xBF];                         // 0x19
    void (*mAuxCallback[3])(void* chans, void* context); // 0xD8
    void* mAuxCallbackContext[3];           // 0xE4
    static u8 sZeroBuffer[256];
};

class Util {
public:
    enum PanCurve { PAN_CURVE_SQRT, PAN_CURVE_SINCOS, PAN_CURVE_LINEAR };
    struct PanInfo {
        PanCurve curve;  // 0x0
        bool centerZero; // 0x4
        bool zeroClamp;  // 0x5
        PanInfo() : curve(PAN_CURVE_SQRT), centerZero(false), zeroClamp(false) {}
    };
    static u16 CalcLpfFreq(f32 scale);
    static f32 CalcPitchRatio(int pitch);
    static f32 CalcVolumeRatio(f32 dB);
    static f32 CalcPanRatio(f32 pan, const PanInfo& info);
    static f32 CalcSurroundPanRatio(f32 pan, const PanInfo& info);
    /* reference to data in a file: an address or an offset from the start of the block */
    enum RefType { REFTYPE_ADDRESS, REFTYPE_OFFSET };
    template <typename T0, typename T1, typename T2, typename T3> struct DataRef {
        u8 refType;   // 0x0
        u8 dataType;  // 0x1
        u16 reserved; // 0x2
        u32 value;    // 0x4
    };
    template <typename T> struct Table {
        u32 count;  // 0x0
        T items[1]; // 0x4
    };
    static const void* GetDataRefAddressImpl(RefType type, ulong value, const void* base);
    template <typename T0, typename T1, typename T2, typename T3>
    static const T0* GetDataRefAddress0(const DataRef<T0, T1, T2, T3>& ref, const void* base) {
        return static_cast<const T0*>(GetDataRefAddressImpl(static_cast<RefType>(ref.refType), ref.value, base));
    }
    template <typename T0, typename T1, typename T2, typename T3>
    static const T3* GetDataRefAddress3(const DataRef<T0, T1, T2, T3>& ref, const void* base) {
        return static_cast<const T3*>(GetDataRefAddressImpl(static_cast<RefType>(ref.refType), ref.value, base));
    }
};

/* ---------- AxVoice ---------- */
inline int CalcAxvpbDelta(u16 init, u16 target) {
    if (init == target) {
        return 0;
    }
    return (target - init) / AX_SAMPLES_PER_FRAME;
}
#define AX_MAX_VOLUME 32768
inline u16 CalcMixVolume(f32 volume) {
    if (volume <= 0.0f) {
        return 0;
    }
    return ut::Min<u32>(0xFFFF, AX_MAX_VOLUME * volume);
}
class AxVoice;
extern "C" {
bool nw4r_snd_AxVoice_IsPlayFinished(const AxVoice* self);
void nw4r_snd_AxVoice_SetLoopStart(AxVoice* self, const void* base, u32 samples);
void nw4r_snd_AxVoice_SetLoopEnd(AxVoice* self, const void* base, u32 samples);
void nw4r_snd_AxVoice_StopAtPoint(AxVoice* self, const void* base, u32 samples);
u32 nw4r_snd_AxVoice_GetCurrentPlayingSample(const AxVoice* self);
}
class AxVoiceParamBlock;
extern "C" void nw4r_snd_AxVoiceParamBlock_UpdateDelta(AxVoiceParamBlock* self);
class AxVoiceParamBlock {
public:
    bool IsAvailable() const { return mVpb != NULL; }
    bool IsRun() const { return IsAvailable() && mVpb->pb.state == AX_VOICE_RUN; }
    void SetVoiceStateRun() { if (IsAvailable()) AXSetVoiceState(mVpb, AX_VOICE_RUN); }
    void SetVoiceStateStop() { if (IsRun()) AXSetVoiceState(mVpb, AX_VOICE_STOP); }
    void Sync() { nw4r_snd_AxVoiceParamBlock_UpdateDelta(this); }
    u32 GetCurrentAddress() const { return IsAvailable() ? (mVpb->pb.addr.currentAddressHi << 16) + mVpb->pb.addr.currentAddressLo : 0; }
    u32 GetLoopAddress() const { return IsAvailable() ? (mVpb->pb.addr.loopAddressHi << 16) + mVpb->pb.addr.loopAddressLo : 0; }
    u32 GetEndAddress() const { return IsAvailable() ? (mVpb->pb.addr.endAddressHi << 16) + mVpb->pb.addr.endAddressLo : 0; }
    void SetVoiceAddr(const AXPBADDR& addr) { if (IsAvailable()) AXSetVoiceAddr(mVpb, const_cast<AXPBADDR*>(&addr)); }
#define WB_VPB_SETTER(NAME, ARG, ...) void NAME(ARG) { ut::InterruptLock lock; if (!IsAvailable()) { lock.Unlock(); return; } __VA_ARGS__ lock.Unlock(); }
    WB_VPB_SETTER(SetVoiceType, u16 type, mVpb->pb.type = type; mSync |= AX_PBSYNC_TYPE;)
    WB_VPB_SETTER(SetVoiceRmtOn, u16 on, mVpb->pb.remote = on; mSync |= AX_PBSYNC_REMOTE;)
    WB_VPB_SETTER(SetVoiceLoop, u16 loop, mVpb->pb.addr.loopFlag = loop;
        if (!(mVpb->sync & AX_PBSYNC_ADDR)) { mVpb->sync |= AX_PBSYNC_LOOP_FLAG; })
    WB_VPB_SETTER(SetVoiceLoopAddr, u32 addr, mVpb->pb.addr.loopAddressHi = addr >> 16; mVpb->pb.addr.loopAddressLo = addr;
        if (!(mVpb->sync & AX_PBSYNC_ADDR)) { mVpb->sync |= AX_PBSYNC_LOOP_ADDR; })
    WB_VPB_SETTER(SetVoiceEndAddr, u32 addr, mVpb->pb.addr.endAddressHi = addr >> 16; mVpb->pb.addr.endAddressLo = addr;
        if (!(mVpb->sync & AX_PBSYNC_ADDR)) { mVpb->sync |= AX_PBSYNC_END_ADDR; })
    WB_VPB_SETTER(SetVoiceAdpcm, const AXPBADPCM& adpcm, memcpy(&mVpb->pb.adpcm, &adpcm, sizeof(AXPBADPCM)); mSync |= AX_PBSYNC_ADPCM;)
    WB_VPB_SETTER(SetVoiceAdpcmLoop, const AXPBADPCMLOOP& loop, memcpy(&mVpb->pb.adpcmLoop, &loop, sizeof(AXPBADPCMLOOP)); mSync |= AX_PBSYNC_ADPCM_LOOP;)
    WB_VPB_SETTER(SetVoiceSrc, const AXPBSRC& src, memcpy(&mVpb->pb.src, &src, sizeof(AXPBSRC)); mSync &= ~AX_PBSYNC_SRC_RATIO; mSync |= AX_PBSYNC_SRC;)
    WB_VPB_SETTER(SetVoiceSrcRatio, f32 ratio, u32 ratioBits = 65536 * ratio; mVpb->pb.src.ratioHi = ratioBits >> 16; mVpb->pb.src.ratioLo = ratioBits;
        if (!(mSync & AX_PBSYNC_SRC)) { mSync |= AX_PBSYNC_SRC_RATIO; })
    void SetVoiceMix(const AXPBMIX& mix, bool syncNow);
    AXVPB* mVpb;                    // 0x0
    u32 mSync;                      // 0x4
    volatile AXPBVE mPrevVeSetting; // 0x8
    bool mFirstVeUpdateFlag;        // 0xC
    u16 mVolume;                    // 0xE
};
class AxVoice {
public:
    enum AxVoiceCallbackStatus { CALLBACK_STATUS_CANCEL, CALLBACK_STATUS_DROP_DSP };
    typedef void (*AxVoiceCallback)(AxVoice* dropVoice, AxVoiceCallbackStatus status, void* arg);
    enum Format { FORMAT_PCM32, FORMAT_PCM16, FORMAT_PCM8, FORMAT_ADPCM };
    enum VoiceType { VOICE_TYPE_NORMAL, VOICE_TYPE_STREAM };
    enum SrcType { SRC_NONE, SRC_LINEAR, SRC_4TAP_8K, SRC_4TAP_12K, SRC_4TAP_16K, SRC_4TAP_AUTO };
    struct MixParam { u16 vL, vR, vS, vAuxAL, vAuxAR, vAuxAS, vAuxBL, vAuxBR, vAuxBS, vAuxCL, vAuxCR, vAuxCS; };
    struct RemoteMixParam { u16 vMain0, vAux0, vMain1, vAux1, vMain2, vAux2, vMain3, vAux3; };

    AxVoice();
    ~AxVoice();
    bool IsRun() const { return mVpb.IsRun(); }
    void Run() { mVpb.SetVoiceStateRun(); }
    void Stop() { mVpb.SetVoiceStateStop(); }
    void Sync() { mVpb.Sync(); }
    Format GetFormat() const { return mFormat; }

    void Setup(const void* wave, Format format, int sampleRate);
    bool IsPlayFinished() const { return nw4r_snd_AxVoice_IsPlayFinished(this); }
    void SetLoopStart(const void* base, u32 samples) { nw4r_snd_AxVoice_SetLoopStart(this, base, samples); }
    void SetLoopEnd(const void* base, u32 samples) { nw4r_snd_AxVoice_SetLoopEnd(this, base, samples); }
    void SetLoopFlag(bool loop);
    void StopAtPoint(const void* base, u32 samples) { nw4r_snd_AxVoice_StopAtPoint(this, base, samples); }
    bool IsDataAddressCoverd(const void* begin, const void* end) const;
    u32 GetCurrentPlayingSample() const { return nw4r_snd_AxVoice_GetCurrentPlayingSample(this); }
    void SetPriority(ulong priority);
    void SetVoiceType(VoiceType type);
    void EnableRemote(bool enable);
    void ResetDelta();
    void SetAddr(bool loop, const void* wave, u32 offset, u32 loopStart, u32 loopEnd);
    void SetSrcType(SrcType type, f32 pitch);
    void SetAdpcm(const AdpcmParam* param);
    void SetAdpcmLoop(const AdpcmLoopParam* param);
    bool SetMix(const MixParam& param);
    void SetRmtMix(const RemoteMixParam& param);
    void SetSrc(f32 ratio, bool initial);
    void SetVe(f32 volume, f32 initVolume);
    void SetLpf(u16 freq);
    void SetRemoteFilter(u8 filter);
    bool IsNeedNextUpdate(const MixParam& param) const;
    f32 GetDspRatio(f32 ratio) const { return (ratio * mSampleRate) / AX_SAMPLE_RATE; }
    static u32 GetDspAddressBySample(const void* base, u32 samples, Format format) {
        if (base != NULL) {
            base = OSCachedToPhysical(base);
        }
        u32 addr = 0;
        switch (format) {
        case FORMAT_ADPCM:
            addr = samples / AX_ADPCM_SAMPLES_PER_FRAME * AX_ADPCM_NIBBLES_PER_FRAME + samples % AX_ADPCM_SAMPLES_PER_FRAME + (u32)base * 2 + 2;
            break;
        case FORMAT_PCM8:
            addr = (u32)base + samples;
            break;
        case FORMAT_PCM16:
            addr = (u32)base / 2 + samples;
            break;
        }
        return addr;
    }
    static u32 GetSampleByDspAddress(const void* base, u32 addr, Format format) {
        if (base != NULL) {
            base = OSCachedToPhysical(base);
        }
        u32 samples = 0;
        switch (format) {
        case FORMAT_ADPCM:
            addr -= (u32)base * 2;
            samples = addr % AX_ADPCM_NIBBLES_PER_FRAME + addr / AX_ADPCM_NIBBLES_PER_FRAME * AX_ADPCM_SAMPLES_PER_FRAME - 2;
            break;
        case FORMAT_PCM8:
            samples = addr - (u32)base;
            break;
        case FORMAT_PCM16:
            samples = addr - (u32)base / 2;
            break;
        }
        return samples;
    }
    static u32 GetSampleByByte(u32 bytes, Format format) {
        u32 samples = 0;
        switch (format) {
        case FORMAT_ADPCM: {
            u32 frames = bytes / AX_ADPCM_BYTES_PER_FRAME;
            u32 rest = bytes % AX_ADPCM_BYTES_PER_FRAME;
            samples = frames * AX_ADPCM_SAMPLES_PER_FRAME;
            if (rest != 0) {
                samples += (rest - 1) * 2;
            }
            break;
        }
        case FORMAT_PCM8:
            samples = bytes;
            break;
        case FORMAT_PCM16:
            samples = bytes / 2;
            break;
        }
        return samples;
    }
    static u16 GetAxFormat(Format format) { /* AX_SAMPLE_FORMAT_xxx */
        switch (format) {
        case FORMAT_ADPCM:
            return 0;
        case FORMAT_PCM8:
            return 25;
        case FORMAT_PCM16:
            return 10;
        }
        return 0;
    }
    static void CalcOffsetAdpcmParam(u16* predScale, u16* yn1, u16* yn2, ulong offset, const void* data, const AdpcmParam& param);

    AxVoiceParamBlock mVpb;    // 0x0
    const void* mWaveData;     // 0x10
    Format mFormat;            // 0x14
    int mSampleRate;           // 0x18
    bool mFirstMixUpdateFlag;  // 0x1C
    bool mReserveForFreeFlag;  // 0x1D
    MixParam mMixPrev;         // 0x1E
    AxVoiceCallback mCallback; // 0x38
    void* mCallbackData;       // 0x3C
    ut::LinkListNode node;     // 0x40
};
extern "C" {
void nw4r_snd_AxVoice_SetVoiceType(AxVoice* self, AxVoice::VoiceType type);
void nw4r_snd_AxVoice_EnableRemote(AxVoice* self, bool enable);
void nw4r_snd_AxVoice_SetAddr(AxVoice* self, bool loop, const void* wave, u32 offset, u32 loopStart, u32 loopEnd);
void nw4r_snd_AxVoice_SetAdpcm(AxVoice* self, const AdpcmParam* param);
bool nw4r_snd_AxVoice_SetMix(AxVoice* self, const AxVoice::MixParam& param);
void nw4r_snd_AxVoice_SetSrc(AxVoice* self, f32 ratio, bool initial);
}
inline void AxVoice::SetVoiceType(VoiceType type) { nw4r_snd_AxVoice_SetVoiceType(this, type); }
inline void AxVoice::EnableRemote(bool enable) { nw4r_snd_AxVoice_EnableRemote(this, enable); }
inline void AxVoice::SetAddr(bool loop, const void* wave, u32 offset, u32 loopStart, u32 loopEnd) { nw4r_snd_AxVoice_SetAddr(this, loop, wave, offset, loopStart, loopEnd); }
inline void AxVoice::SetAdpcm(const AdpcmParam* param) { nw4r_snd_AxVoice_SetAdpcm(this, param); }
inline bool AxVoice::SetMix(const MixParam& param) { return nw4r_snd_AxVoice_SetMix(this, param); }
inline void AxVoice::SetSrc(f32 ratio, bool initial) { nw4r_snd_AxVoice_SetSrc(this, ratio, initial); }

class AxVoiceManager {
public:
    static AxVoiceManager& GetInstance();
    AxVoice* AcquireAxVoice(ulong priority, AxVoice::AxVoiceCallback callback, void* arg);
    void FreeAxVoice(AxVoice* voice);
};

/* ---------- Voice ---------- */
class Voice : public DisposeCallback {
public:
    enum VoiceCallbackStatus { CALLBACK_STATUS_FINISH_WAVE, CALLBACK_STATUS_CANCEL, CALLBACK_STATUS_DROP_VOICE, CALLBACK_STATUS_DROP_DSP };
    typedef void (*VoiceCallback)(Voice* dropVoice, VoiceCallbackStatus status, void* arg);
    enum VoiceSyncFlag {
        SYNC_AX_SRC_INITIAL = (1 << 0), SYNC_AX_VOICE = (1 << 1), SYNC_AX_SRC = (1 << 2), SYNC_AX_VE = (1 << 3),
        SYNC_AX_MIX = (1 << 4), SYNC_AX_LPF = (1 << 5), SYNC_AX_BIQUAD = (1 << 6), SYNC_AX_REMOTE = (1 << 7)
    };
    static const int PRIORITY_MAX = 255;
    static const int VOICES_MIN = 1;
    static const int VOICES_MAX = 4;

    Voice();
    virtual ~Voice();
    virtual void InvalidateData(const void* start, const void* end);
    virtual void InvalidateWaveData(const void* start, const void* end);

    int GetPriority() const { return mPriority; }
    int GetAxVoiceCount() const { return mChannelCount * mVoiceOutCount; }
    bool IsActive() const { return mAxVoice[0][0] != NULL; }
    bool IsPlayFinished() const { return IsActive() && mAxVoice[0][0]->IsPlayFinished(); }

    void InitParam(int channels, int voices, VoiceCallback callback, void* arg);
    void StopFinished();
    void Calc();
    void Update();
    bool Acquire(int channels, int voices, int priority, VoiceCallback callback, void* arg);
    void Free();
    void Setup(const WaveData& data, u32 offset);
    void Start();
    void Stop();
    void Pause(bool flag);
    void SetVolume(f32 volume);
    void SetVeVolume(f32 target, f32 init);
    void SetPitch(f32 pitch);
    void SetPanMode(PanMode mode);
    void SetPanCurve(PanCurve curve);
    void SetPan(f32 pan);
    void SetSurroundPan(f32 pan);
    void SetLpfFreq(f32 freq);
    void SetRemoteFilter(int filter);
    void SetOutputLine(int flag);
    void SetMainOutVolume(f32 volume);
    void SetMainSend(f32 send);
    void SetFxSend(AuxBus bus, f32 send);
    void SetRemoteOutVolume(int remote, f32 volume);
    void SetRemoteSend(int remote, f32 send);
    void SetRemoteFxSend(int remote, f32 send);
    void SetVoiceOutParam(int voice, const VoiceOutParam& param);
    void SetPriority(int priority);
    void UpdateVoicesPriority();
    void SetAdpcmLoop(int channel, const AdpcmLoopParam* param);
    u32 GetCurrentPlayingSample() const;
    AxVoice::Format GetFormat() const;
    void SetLoopStart(int channel, const void* base, u32 samples);
    void SetLoopEnd(int channel, const void* base, u32 samples);
    void SetLoopFlag(bool loop);
    void StopAtPoint(int channel, const void* base, u32 samples);
    void SetVoiceType(AxVoice::VoiceType type);

    void CalcAxSrc(bool initial) {
        for (int i = 0; i < mVoiceOutCount; i++) {
            f32 ratio = mPitch;
            if (!ignoreVoicePitch_) {
                ratio *= mVoiceOutParam[i].pitch;
            }
            for (int j = 0; j < mChannelCount; j++) {
                AxVoice* axVoice = mAxVoice[j][i];
                if (axVoice != NULL) {
                    axVoice->SetSrc(ratio, initial);
                }
            }
        }
    }
    void CalcAxVe();
    bool CalcAxMix();
    void CalcAxLpf() {
        for (int i = 0; i < mVoiceOutCount; i++) {
            u16 freq = Util::CalcLpfFreq(mLpfFreq + mVoiceOutParam[i].lpf);
            for (int j = 0; j < mChannelCount; j++) {
                AxVoice* axVoice = mAxVoice[j][i];
                if (axVoice != NULL) {
                    axVoice->SetLpf(freq);
                }
            }
        }
    }
    void CalcAxRemoteFilter() {
        for (int i = 0; i < mVoiceOutCount; i++) {
            for (int j = 0; j < mChannelCount; j++) {
                AxVoice* axVoice = mAxVoice[j][i];
                if (axVoice != NULL) {
                    axVoice->SetRemoteFilter(mRemoteFilter);
                }
            }
        }
    }
    void SyncAxVoice() {
        for (int i = 0; i < mChannelCount; i++) {
            for (int j = 0; j < mVoiceOutCount; j++) {
                AxVoice* axVoice = mAxVoice[i][j];
                if (axVoice != NULL) {
                    axVoice->Sync();
                }
            }
        }
    }
    void RunAllAxVoice() {
        for (int i = 0; i < mChannelCount; i++) {
            for (int j = 0; j < mVoiceOutCount; j++) {
                AxVoice* axVoice = mAxVoice[i][j];
                if (axVoice != NULL) {
                    axVoice->Run();
                }
            }
        }
    }
    void StopAllAxVoice() {
        for (int i = 0; i < mChannelCount; i++) {
            for (int j = 0; j < mVoiceOutCount; j++) {
                AxVoice* axVoice = mAxVoice[i][j];
                if (axVoice != NULL) {
                    axVoice->Stop();
                }
            }
        }
    }
    void ResetDelta();
    static void AxVoiceCallbackFunc(AxVoice* dropVoice, AxVoice::AxVoiceCallbackStatus status, void* arg);
    void TransformDpl2Pan(f32* pan, f32* surroundPan, f32 inPan, f32 inSurroundPan);
    void CalcMixParam(int channel, int voice, AxVoice::MixParam* mix, AxVoice::RemoteMixParam* rmtMix);

    AxVoice* mAxVoice[CHANNEL_MAX][VOICES_MAX]; // 0xC
    VoiceOutParam mVoiceOutParam[VOICES_MAX];   // 0x2C
    int mChannelCount;                          // 0x8C
    int mVoiceOutCount;                         // 0x90
    VoiceCallback mCallback;                    // 0x94
    void* mCallbackArg;                         // 0x98
    bool mIsActive;                             // 0x9C
    bool mIsStarting;                           // 0x9D
    bool mIsStarted;                            // 0x9E
    bool mIsPause;                              // 0x9F
    bool mIsPausing;                            // 0xA0
    bool ignoreVoicePitch_;        // 0xA1
    u8 mSyncFlag;                               // 0xA2
    u8 mRemoteFilter;                           // 0xA3
    int mPriority;                              // 0xA4
    f32 mPan;                                   // 0xA8
    f32 mSurroundPan;                           // 0xAC
    f32 mLpfFreq;                               // 0xB0
    int mOutputLineFlag;                        // 0xB4
    f32 mMainOutVolume;                         // 0xB8
    f32 mMainSend;                              // 0xBC
    f32 mFxSend[AUX_BUS_NUM];                   // 0xC0
    f32 mRemoteOutVolume[WPAD_MAX_CONTROLLERS]; // 0xCC
    f32 mRemoteSend[WPAD_MAX_CONTROLLERS];      // 0xDC
    f32 mRemoteFxSend[WPAD_MAX_CONTROLLERS];    // 0xEC
    f32 mPitch;                                 // 0xFC
    f32 mVolume;                                // 0x100
    f32 mVeInitVolume;                          // 0x104
    f32 mVeTargetVolume;                        // 0x108
    PanMode mPanMode;                           // 0x10C
    PanCurve mPanCurve;                         // 0x110
    ut::LinkListNode node;                      // 0x114
};
typedef ut::LinkList<Voice, offsetof(Voice, node)> VoiceList;
extern "C" {
Voice* __ct__Q44nw4r3snd6detail5VoiceFv(Voice* self);
void nw4r_snd_Voice_InitParam(Voice* self, int channels, int voices, Voice::VoiceCallback callback, void* arg);
void nw4r_snd_Voice_Calc(Voice* self);
void nw4r_snd_Voice_Update(Voice* self);
bool nw4r_snd_Voice_Acquire(Voice* self, int channels, int voices, int priority, Voice::VoiceCallback callback, void* arg);
void nw4r_snd_Voice_Setup(Voice* self, const WaveData& data, u32 offset);
void nw4r_snd_Voice_Start(Voice* self);
void nw4r_snd_Voice_Pause(Voice* self, bool flag);
AxVoice::Format nw4r_snd_Voice_GetFormat(const Voice* self);
void nw4r_snd_Voice_SetVolume(Voice* self, f32 volume);
void nw4r_snd_Voice_SetVeVolume(Voice* self, f32 target, f32 init);
void nw4r_snd_Voice_SetPitch(Voice* self, f32 pitch);
void nw4r_snd_Voice_SetPanMode(Voice* self, PanMode mode);
void nw4r_snd_Voice_SetPanCurve(Voice* self, PanCurve curve);
void nw4r_snd_Voice_SetPan(Voice* self, f32 pan);
void nw4r_snd_Voice_SetSurroundPan(Voice* self, f32 pan);
void nw4r_snd_Voice_SetLpfFreq(Voice* self, f32 freq);
void nw4r_snd_Voice_SetRemoteFilter(Voice* self, int filter);
void nw4r_snd_Voice_SetOutputLineFlag(Voice* self, int flag);
void nw4r_snd_Voice_SetMainOutVolume(Voice* self, f32 volume);
void nw4r_snd_Voice_SetMainSend(Voice* self, f32 send);
void nw4r_snd_Voice_SetFxSend(Voice* self, AuxBus bus, f32 send);
void nw4r_snd_Voice_SetRemoteOutVolume(Voice* self, int remote, f32 volume);
void nw4r_snd_Voice_SetRemoteSend(Voice* self, int remote, f32 send);
void nw4r_snd_Voice_SetRemoteFxSend(Voice* self, int remote, f32 send);
void nw4r_snd_Voice_SetVoiceOutParam(Voice* self, int voice, const VoiceOutParam& param);
void nw4r_snd_Voice_SetPriority(Voice* self, int priority);
void nw4r_snd_Voice_UpdateVoicesPriority(Voice* self);
u32 nw4r_snd_Voice_GetCurrentPlayingSample(const Voice* self);
void nw4r_snd_Voice_SetLoopStart(Voice* self, int channel, const void* base, u32 samples);
void nw4r_snd_Voice_SetLoopEnd(Voice* self, int channel, const void* base, u32 samples);
void nw4r_snd_Voice_SetLoopFlag(Voice* self, bool loop);
void nw4r_snd_Voice_StopAtPoint(Voice* self, int channel, const void* base, u32 samples);
void nw4r_snd_Voice_SetVoiceType(Voice* self, AxVoice::VoiceType type);
void nw4r_snd_Voice_CalcVe(Voice* self);
bool nw4r_snd_Voice_CalcMix(Voice* self);
void nw4r_snd_Voice_CalcMixParam(Voice* self, int channel, int voice, AxVoice::MixParam* mix, AxVoice::RemoteMixParam* rmtMix);
}
inline void Voice::InitParam(int channels, int voices, VoiceCallback callback, void* arg) { nw4r_snd_Voice_InitParam(this, channels, voices, callback, arg); }
inline void Voice::Calc() { nw4r_snd_Voice_Calc(this); }
inline void Voice::Update() { nw4r_snd_Voice_Update(this); }
inline bool Voice::Acquire(int channels, int voices, int priority, VoiceCallback callback, void* arg) { return nw4r_snd_Voice_Acquire(this, channels, voices, priority, callback, arg); }
inline void Voice::Setup(const WaveData& data, u32 offset) { nw4r_snd_Voice_Setup(this, data, offset); }
inline void Voice::Start() { nw4r_snd_Voice_Start(this); }
inline void Voice::Pause(bool flag) { nw4r_snd_Voice_Pause(this, flag); }
inline AxVoice::Format Voice::GetFormat() const { return nw4r_snd_Voice_GetFormat(this); }
inline void Voice::SetVolume(f32 volume) { nw4r_snd_Voice_SetVolume(this, volume); }
inline void Voice::SetVeVolume(f32 target, f32 init) { nw4r_snd_Voice_SetVeVolume(this, target, init); }
inline void Voice::SetPitch(f32 pitch) { nw4r_snd_Voice_SetPitch(this, pitch); }
inline void Voice::SetPanMode(PanMode mode) { nw4r_snd_Voice_SetPanMode(this, mode); }
inline void Voice::SetPanCurve(PanCurve curve) { nw4r_snd_Voice_SetPanCurve(this, curve); }
inline void Voice::SetPan(f32 pan) { nw4r_snd_Voice_SetPan(this, pan); }
inline void Voice::SetSurroundPan(f32 pan) { nw4r_snd_Voice_SetSurroundPan(this, pan); }
inline void Voice::SetLpfFreq(f32 freq) { nw4r_snd_Voice_SetLpfFreq(this, freq); }
inline void Voice::SetRemoteFilter(int filter) { nw4r_snd_Voice_SetRemoteFilter(this, filter); }
inline void Voice::SetOutputLine(int flag) { nw4r_snd_Voice_SetOutputLineFlag(this, flag); }
inline void Voice::SetMainOutVolume(f32 volume) { nw4r_snd_Voice_SetMainOutVolume(this, volume); }
inline void Voice::SetMainSend(f32 send) { nw4r_snd_Voice_SetMainSend(this, send); }
inline void Voice::SetFxSend(AuxBus bus, f32 send) { nw4r_snd_Voice_SetFxSend(this, bus, send); }
inline void Voice::SetRemoteOutVolume(int remote, f32 volume) { nw4r_snd_Voice_SetRemoteOutVolume(this, remote, volume); }
inline void Voice::SetRemoteSend(int remote, f32 send) { nw4r_snd_Voice_SetRemoteSend(this, remote, send); }
inline void Voice::SetRemoteFxSend(int remote, f32 send) { nw4r_snd_Voice_SetRemoteFxSend(this, remote, send); }
inline void Voice::SetVoiceOutParam(int voice, const VoiceOutParam& param) { nw4r_snd_Voice_SetVoiceOutParam(this, voice, param); }
inline void Voice::SetPriority(int priority) { nw4r_snd_Voice_SetPriority(this, priority); }
inline void Voice::UpdateVoicesPriority() { nw4r_snd_Voice_UpdateVoicesPriority(this); }
inline u32 Voice::GetCurrentPlayingSample() const { return nw4r_snd_Voice_GetCurrentPlayingSample(this); }
inline void Voice::SetLoopStart(int channel, const void* base, u32 samples) { nw4r_snd_Voice_SetLoopStart(this, channel, base, samples); }
inline void Voice::SetLoopEnd(int channel, const void* base, u32 samples) { nw4r_snd_Voice_SetLoopEnd(this, channel, base, samples); }
inline void Voice::SetLoopFlag(bool loop) { nw4r_snd_Voice_SetLoopFlag(this, loop); }
inline void Voice::StopAtPoint(int channel, const void* base, u32 samples) { nw4r_snd_Voice_StopAtPoint(this, channel, base, samples); }
inline void Voice::SetVoiceType(AxVoice::VoiceType type) { nw4r_snd_Voice_SetVoiceType(this, type); }
inline void Voice::CalcAxVe() { nw4r_snd_Voice_CalcVe(this); }
inline bool Voice::CalcAxMix() { return nw4r_snd_Voice_CalcMix(this); }
inline void Voice::CalcMixParam(int channel, int voice, AxVoice::MixParam* mix, AxVoice::RemoteMixParam* rmtMix) { nw4r_snd_Voice_CalcMixParam(this, channel, voice, mix, rmtMix); }

class VoiceManager;
extern "C" {
Voice* nw4r_snd_VoiceManager_AllocVoice(VoiceManager* self, int channels, int voices, int priority, Voice::VoiceCallback callback, void* arg);
void nw4r_snd_VoiceManager_FreeVoice(VoiceManager* self, Voice* voice);
void nw4r_snd_VoiceManager_ChangeVoicePriority(VoiceManager* self, Voice* voice);
void nw4r_snd_VoiceManager_UpdateAllVoicesSync(VoiceManager* self, u32 syncFlag);
}
class VoiceManager {
public:
    static VoiceManager& GetInstance();
    Voice* AllocVoice(int channels, int voices, int priority, Voice::VoiceCallback callback, void* arg) { return nw4r_snd_VoiceManager_AllocVoice(this, channels, voices, priority, callback, arg); }
    void FreeVoice(Voice* voice) { nw4r_snd_VoiceManager_FreeVoice(this, voice); }
    void NotifyVoiceUpdate();
    void ChangeVoicePriority(Voice* voice) { nw4r_snd_VoiceManager_ChangeVoicePriority(this, voice); }
    void UpdateAllVoicesSync(u32 syncFlag) { nw4r_snd_VoiceManager_UpdateAllVoicesSync(this, syncFlag); }
    const VoiceList& GetVoiceList() const { return mPrioVoiceList; }

    void AppendVoiceList(Voice* voice) {
        ut::InterruptLock lock;
        mFreeVoiceList.Erase(voice);
        VoiceList::RevIterator it = mPrioVoiceList.GetEndReverseIter();
        for (; it != mPrioVoiceList.GetBeginReverseIter(); ++it) {
            if (it->GetPriority() <= voice->GetPriority()) {
                break;
            }
        }
        mPrioVoiceList.Insert(it.GetBase(), voice);
        lock.Unlock();
    }
    void RemoveVoiceList(Voice* voice) {
        ut::InterruptLock lock;
        mPrioVoiceList.Erase(voice);
        mFreeVoiceList.PushBack(voice);
        lock.Unlock();
    }
    void UpdateEachVoicePriority(const VoiceList::Iterator& begin, const VoiceList::Iterator& end) {
        for (VoiceList::Iterator it = begin; it != end; ++it) {
            if (it->GetPriority() <= 1) {
                return;
            }
            if (it->GetPriority() != Voice::PRIORITY_MAX) {
                it->UpdateVoicesPriority();
            }
        }
    }
    int DropLowestPriorityVoice(int priority) {
        int dropped = 0;
        if (mFreeVoiceList.IsEmpty()) {
            Voice& voice = mPrioVoiceList.GetFront();
            if (voice.GetPriority() > priority) {
                return 0;
            }
            dropped = voice.GetAxVoiceCount();
            voice.Stop();
            voice.Free();
            if (voice.mCallback != NULL) {
                voice.mCallback(&voice, Voice::CALLBACK_STATUS_DROP_VOICE, voice.mCallbackArg);
            }
        }
        return dropped;
    }

    bool mInitialized;        // 0x0
    VoiceList mPrioVoiceList; // 0x4
    VoiceList mFreeVoiceList; // 0x10
};

} // namespace detail

/* ------------------------------------------------------------------ sounds and players */
class SoundHandle;
class SoundPlayer;
class SoundActor;

struct SoundParam {
    f32 volume;      // 0x0
    f32 pitch;       // 0x4
    f32 pan;         // 0x8
    f32 surroundPan; // 0xC
    f32 fxSend;      // 0x10
    f32 lpf;         // 0x14
    int priority;    // 0x18
    SoundParam() : volume(1.0f), pitch(1.0f), pan(0.0f), surroundPan(0.0f), fxSend(0.0f), lpf(0.0f), priority(0) {}
};
struct ActorValues {
    f32 volume; // 0x0
    f32 pitch;  // 0x4
    f32 pan;    // 0x8
    ActorValues() : volume(1.0f), pitch(1.0f), pan(0.0f) {}
};

namespace detail {
class BasicSound;
class PlayerHeap;
class ExternalSoundPlayer;
template <typename TValue, typename TTime> class MoveValue {
public:
    MoveValue() : mOrigin(TValue()), mTarget(TValue()), mFrame(TTime()), mCounter(TTime()) {}
    void InitValue(TValue value) {
        mOrigin = value;
        mTarget = value;
        mFrame = 0;
        mCounter = 0;
    }
    bool IsFinished() const { return mCounter >= mFrame; }
    TValue GetValue() const {
        if (IsFinished()) {
            return mTarget;
        }
        return mOrigin + mCounter * (mTarget - mOrigin) / mFrame;
    }
    void Update() {
        if (mCounter < mFrame) {
            mCounter++;
        }
    }
    void SetTarget(TValue target, TTime frame) {
        mOrigin = GetValue();
        mTarget = target;
        mFrame = frame;
        mCounter = 0;
    }
    TValue mOrigin; // 0x0
    TValue mTarget; // 0x4
    TTime mFrame;   // 0x8
    TTime mCounter; // 0xC
};
} // namespace detail

namespace detail {
class SoundThread {
public:
    static SoundThread& GetInstance();
    void SoundThreadProc();
    enum { MSG_AX_CALLBACK = 1, MSG_SHUTDOWN = 2 };
    struct SoundFrameCallback {
        ut::LinkListNode node;                // 0x0 (the pointer to the virtual table follows)
        virtual ~SoundFrameCallback() {}      // 0x8
        virtual void OnBeginSoundFrame() {}   // 0xC
        virtual void OnEndSoundFrame() {}     // 0x10
    };
    void Lock() { OSLockMutex(&mMutex); }
    void Unlock() { OSUnlockMutex(&mMutex); }
    struct PlayerCallback {
        ut::LinkListNode node;                   // 0x0 (the pointer to the virtual table follows)
        virtual ~PlayerCallback() {}             // 0x8
        virtual void OnUpdateFrameSoundThread() {} // 0xC
        virtual void OnUpdateVoiceSoundThread() {} // 0x10
        virtual void OnShutdownSoundThread() {}  // 0x14
    };
    typedef ut::LinkList<SoundFrameCallback, 0> SoundFrameCallbackList;
    typedef ut::LinkList<PlayerCallback, 0> PlayerCallbackList;
    u8 unk0[0x320];
    u8 mMsgQueue[0x20];                              // 0x320 (OSMessageQueue)
    u8 unk340[0x14];                                 // 0x340
    OSMutex mMutex;                                  // 0x354
    u8 unk36C[0xC];                                  // 0x36C
    SoundFrameCallbackList mSoundFrameCallbackList;  // 0x378
    PlayerCallbackList mPlayerCallbackList;          // 0x384
    u32 mProcessTick;                                // 0x390
    void RegisterPlayerCallback(PlayerCallback* callback);
    void UnregisterPlayerCallback(PlayerCallback* callback);
};
/* Lock of the sound thread. The library ends it in the destructor (see ut::InterruptLock). */
class SoundThreadLock {
public:
    SoundThreadLock() { SoundThread::GetInstance().Lock(); }
    void Unlock() { SoundThread::GetInstance().Unlock(); }
};

class BasicPlayer {
public:
    typedef VoiceOutParam TrackParam; /* parameters of the single voices of a sound */
    BasicPlayer();
    virtual ~BasicPlayer() {}           // 0x8
    virtual bool Start() = 0;           // 0xC
    virtual void Stop() = 0;            // 0x10
    virtual void Pause(bool flag) = 0;  // 0x14
    virtual bool IsActive() const = 0;  // 0x18
    virtual bool IsStarted() const = 0; // 0x1C
    virtual bool IsPause() const = 0;   // 0x20

    void InitParam();
    void SetFxSend(int bus, f32 send);
    f32 GetFxSend(int bus) const;
    void SetRemoteOutVolume(int remote, f32 volume);
    f32 GetRemoteOutVolume(int remote) const;
    f32 GetRemoteSend(int remote) const;
    f32 GetRemoteFxSend(int remote) const;
    u32 GetId() const { return mId; }
    void SetId(u32 id) { mId = id; }
    f32 GetVolume() const { return mVolume; }
    void SetVolume(f32 volume) { mVolume = volume; }
    f32 GetPitch() const { return mPitch; }
    void SetPitch(f32 pitch) { mPitch = pitch; }
    f32 GetPan() const { return mPan; }
    void SetPan(f32 pan) { mPan = pan; }
    f32 GetSurroundPan() const { return mSurroundPan; }
    void SetSurroundPan(f32 pan) { mSurroundPan = pan; }
    f32 GetLpfFreq() const { return mLpfFreq; }
    void SetLpfFreq(f32 freq) { mLpfFreq = freq; }
    int GetRemoteFilter() const { return mRemoteFilter; }
    void SetRemoteFilter(int filter) { mRemoteFilter = filter; }
    int GetOutputLine() const { return mOutputLine; }
    void SetOutputLine(int flags) { mOutputLine = flags; }
    f32 GetMainOutVolume() const { return mMainOutVolume; }
    void SetMainOutVolume(f32 volume) { mMainOutVolume = volume; }
    f32 GetMainSend() const { return mMainSend; }
    void SetMainSend(f32 send) { mMainSend = send; }
    PanMode GetPanMode() const { return mPanMode; }
    void SetPanMode(PanMode mode) { mPanMode = mode; }
    PanCurve GetPanCurve() const { return mPanCurve; }
    void SetPanCurve(PanCurve curve) { mPanCurve = curve; }
    const TrackParam& GetTrackParam(int index) const { return mTrackParam[index]; }

    f32 mVolume;                               // 0x4
    f32 mPitch;                                // 0x8
    f32 mPan;                                  // 0xC
    f32 mSurroundPan;                          // 0x10
    f32 mLpfFreq;                              // 0x14
    int mRemoteFilter;                         // 0x18
    int mOutputLine;                           // 0x1C
    f32 mMainOutVolume;                        // 0x20
    f32 mMainSend;                             // 0x24
    PanMode mPanMode;                          // 0x28
    PanCurve mPanCurve;                        // 0x2C
    f32 mFxSend[AUX_BUS_NUM];                  // 0x30
    f32 mRemoteOutVolume[WPAD_MAX_CONTROLLERS]; // 0x3C
    f32 mRemoteSend[WPAD_MAX_CONTROLLERS];     // 0x4C
    f32 mRemoteFxSend[WPAD_MAX_CONTROLLERS];   // 0x5C
    TrackParam mTrackParam[4];                 // 0x6C
    u32 mId;                                   // 0xCC
};
extern "C" {
void nw4r_snd_BasicPlayer_InitParam(BasicPlayer* self);
void nw4r_snd_BasicPlayer_SetFxSend(BasicPlayer* self, int bus, f32 send);
f32 nw4r_snd_BasicPlayer_GetFxSend(const BasicPlayer* self, int bus);
void nw4r_snd_BasicPlayer_SetRemoteOutVolume(BasicPlayer* self, int remote, f32 volume);
f32 nw4r_snd_BasicPlayer_GetRemoteOutVolume(const BasicPlayer* self, int remote);
f32 nw4r_snd_BasicPlayer_GetRemoteSend(const BasicPlayer* self, int remote);
f32 nw4r_snd_BasicPlayer_GetRemoteFxSend(const BasicPlayer* self, int remote);
}
inline void BasicPlayer::InitParam() { nw4r_snd_BasicPlayer_InitParam(this); }
inline void BasicPlayer::SetFxSend(int bus, f32 send) { nw4r_snd_BasicPlayer_SetFxSend(this, bus, send); }
inline f32 BasicPlayer::GetFxSend(int bus) const { return nw4r_snd_BasicPlayer_GetFxSend(this, bus); }
inline void BasicPlayer::SetRemoteOutVolume(int remote, f32 volume) { nw4r_snd_BasicPlayer_SetRemoteOutVolume(this, remote, volume); }
inline f32 BasicPlayer::GetRemoteOutVolume(int remote) const { return nw4r_snd_BasicPlayer_GetRemoteOutVolume(this, remote); }
inline f32 BasicPlayer::GetRemoteSend(int remote) const { return nw4r_snd_BasicPlayer_GetRemoteSend(this, remote); }
inline f32 BasicPlayer::GetRemoteFxSend(int remote) const { return nw4r_snd_BasicPlayer_GetRemoteFxSend(this, remote); }

class BasicSound {
public:
    struct AmbientParamUpdateCallback {
        virtual ~AmbientParamUpdateCallback() {}
        virtual void detail_UpdateAmbientParam(const void* arg, u32 id, int voiceOutCount, SoundParam* param) = 0; // 0xC
        virtual int detail_GetAmbientPriority(const void* arg, u32 id) = 0;                                       // 0x10
        virtual int GetRequiredVoiceOutCount(const void* arg, u32 id) = 0;                                        // 0x14
    };
    struct AmbientArgUpdateCallback {
        virtual ~AmbientArgUpdateCallback() {}
        virtual void detail_UpdateAmbientArg(void* arg, const BasicSound* sound) = 0; // 0xC
    };
    struct AmbientArgAllocaterCallback {
        virtual ~AmbientArgAllocaterCallback() {}
        virtual void* detail_AllocAmbientArg(u32 size) = 0;                         // 0xC
        virtual void detail_FreeAmbientArg(void* arg, const BasicSound* sound) = 0; // 0x10
    };
    struct AmbientInfo {
        AmbientParamUpdateCallback* paramUpdateCallback;   // 0x0
        AmbientArgUpdateCallback* argUpdateCallback;       // 0x4
        AmbientArgAllocaterCallback* argAllocaterCallback; // 0x8
        void* arg;                                         // 0xC
        u32 argSize;                                       // 0x10
    };
    enum PausePhase { PAUSE_NONE, PAUSE_FADING_OUT, PAUSE_HOLDING, PAUSE_FADING_IN };
    static const u32 INVALID_ID = 0xFFFFFFFF;
    enum { LOWEST_PRIORITY = 0, PRIORITY_MAX = 127, VOICE_OUT_COUNT_MAX = 4 };

    BasicSound(int priority, int ambientPriority);
    virtual const void* GetRuntimeTypeInfo() const;        // 0x8
    virtual ~BasicSound() {}                               // 0xC
    virtual void Shutdown();                               // 0x10
    virtual bool IsPrepared() const = 0;                   // 0x14
    virtual bool IsAttachedTempSpecialHandle() = 0;        // 0x18
    virtual void DetachTempSpecialHandle() = 0;            // 0x1C
    virtual void InitParam();                              // 0x20
    virtual BasicPlayer& GetBasicPlayer() = 0;             // 0x24
    virtual const BasicPlayer& GetBasicPlayer() const = 0; // 0x28
    virtual void OnUpdatePlayerPriority() {}               // 0x2C

    void StartPrepared();
    void Stop(int frames);
    void Pause(bool flag, int frames);
    void FadeIn(int frames);
    void Update();
    void UpdateMoveValue();
    void UpdateParam();
    void AttachPlayerHeap(PlayerHeap* heap);
    void DetachPlayerHeap(PlayerHeap* heap);
    void AttachSoundPlayer(SoundPlayer* player);
    void DetachSoundPlayer(SoundPlayer* player);
    void AttachSoundActor(SoundActor* actor);
    void DetachSoundActor(SoundActor* actor);
    void AttachExternalSoundPlayer(ExternalSoundPlayer* player);
    void DetachExternalSoundPlayer(ExternalSoundPlayer* player);
    int GetVoiceOutCount() const;
    void SetPlayerPriority(int priority);
    void SetAmbientInfo(const AmbientInfo& info);
    static int GetAmbientPriority(const AmbientInfo& info, u32 soundId);
    void SetId(u32 id);
    void UpdatePlayerPriority(int priority);
    void SetPriority(int priority) { mPriority = priority; }
    bool IsAttachedGeneralHandle();
    bool IsAttachedTempGeneralHandle();
    void DetachGeneralHandle();
    void DetachTempGeneralHandle();
    void SetPanMode(PanMode mode);
    void SetPanCurve(PanCurve curve);
    PlayerHeap* GetPlayerHeap() { return mHeap; }
    SoundPlayer* GetSoundPlayer() { return mSoundPlayer; }
    u32 GetId() const { return mId; }
    SoundParam& GetAmbientParam() { return mAmbientParam; }
    void ClearIsFinalizedForCannotAllocateResourceFlag() {}
    int CalcCurrentPlayerPriority() const { return ut::Clamp<int>(mPriority + mAmbientParam.priority, LOWEST_PRIORITY, PRIORITY_MAX); }

    PlayerHeap* mHeap;                          // 0x4
    SoundHandle* mGeneralHandle;                // 0x8
    SoundHandle* mTempGeneralHandle;            // 0xC
    SoundPlayer* mSoundPlayer;                  // 0x10
    SoundActor* actor_;                    // 0x14
    ExternalSoundPlayer* mExtSoundPlayer;       // 0x18
    AmbientInfo ambient_;                   // 0x1C
    SoundParam mAmbientParam;                   // 0x30
    ActorValues actorValues_;                // 0x4C
    MoveValue<f32, int> mFadeVolume;            // 0x58
    MoveValue<f32, int> mPauseFadeVolume;       // 0x68
    bool mStartFlag;                            // 0x78
    bool mStartedFlag;                          // 0x79
    bool mAutoStopFlag;                         // 0x7A
    bool mFadeOutFlag;                          // 0x7B
    PausePhase pausePhase_;                     // 0x7C
    bool resumePending_;                          // 0x80
    int mAutoStopCounter;                       // 0x84
    u32 mUpdateCounter;                         // 0x88
    u8 mPriority;                               // 0x8C
    u8 mVoiceOutCount;                          // 0x8D
    u32 mId;                                    // 0x90
    MoveValue<f32, int> mExtMoveVolume;         // 0x94
    f32 mInitVolume;                            // 0xA4
    f32 mExtPan;                                // 0xA8
    f32 mExtSurroundPan;                        // 0xAC
    f32 mExtPitch;                              // 0xB0
    f32 mLpfFreq;                               // 0xB4
    int mOutputLineFlag;                        // 0xB8
    f32 mMainOutVolume;                         // 0xBC
    f32 mMainSend;                              // 0xC0
    f32 mFxSend[AUX_BUS_NUM];                   // 0xC4
    f32 mRemoteOutVolume[WPAD_MAX_CONTROLLERS]; // 0xD0
    ut::LinkListNode mNodePrio;                 // 0xE0
    ut::LinkListNode mNodePlayerPlay;           // 0xE8
    ut::LinkListNode mNodePlayerPrio;           // 0xF0
    ut::LinkListNode mNodeExtPlay;              // 0xF8
};
extern "C" {
void nw4r_snd_BasicSound_StartPrepared(BasicSound* self);
void nw4r_snd_BasicSound_Stop(BasicSound* self, int frames);
void nw4r_snd_BasicSound_Pause(BasicSound* self, bool flag, int frames);
void nw4r_snd_BasicSound_FadeIn(BasicSound* self, int frames);
void nw4r_snd_BasicSound_Update(BasicSound* self);
void nw4r_snd_BasicSound_UpdateMoveValue(BasicSound* self);
void nw4r_snd_BasicSound_UpdateParam(BasicSound* self);
void nw4r_snd_BasicSound_AttachPlayerHeap(BasicSound* self, PlayerHeap* heap);
void nw4r_snd_BasicSound_DetachPlayerHeap(BasicSound* self, PlayerHeap* heap);
void nw4r_snd_BasicSound_AttachSoundPlayer(BasicSound* self, SoundPlayer* player);
void nw4r_snd_BasicSound_DetachSoundPlayer(BasicSound* self, SoundPlayer* player);
void nw4r_snd_BasicSound_AttachSoundActor(BasicSound* self, SoundActor* actor);
void nw4r_snd_BasicSound_DetachSoundActor(BasicSound* self, SoundActor* actor);
void nw4r_snd_BasicSound_AttachExternalSoundPlayer(BasicSound* self, ExternalSoundPlayer* player);
void nw4r_snd_BasicSound_DetachExternalSoundPlayer(BasicSound* self, ExternalSoundPlayer* player);
int nw4r_snd_BasicSound_GetVoiceOutCount(const BasicSound* self);
void nw4r_snd_BasicSound_SetPlayerPriority(BasicSound* self, int priority);
void nw4r_snd_BasicSound_SetAmbientInfo(BasicSound* self, const BasicSound::AmbientInfo& info);
int nw4r_snd_BasicSound_GetAmbientPriority(const BasicSound::AmbientInfo& info, u32 soundId);
void nw4r_snd_BasicSound_SetId(BasicSound* self, u32 id);
}
inline void BasicSound::StartPrepared() { nw4r_snd_BasicSound_StartPrepared(this); }
inline void BasicSound::Stop(int frames) { nw4r_snd_BasicSound_Stop(this, frames); }
inline void BasicSound::Pause(bool flag, int frames) { nw4r_snd_BasicSound_Pause(this, flag, frames); }
inline void BasicSound::FadeIn(int frames) { nw4r_snd_BasicSound_FadeIn(this, frames); }
inline void BasicSound::Update() { nw4r_snd_BasicSound_Update(this); }
inline void BasicSound::UpdateMoveValue() { nw4r_snd_BasicSound_UpdateMoveValue(this); }
inline void BasicSound::UpdateParam() { nw4r_snd_BasicSound_UpdateParam(this); }
inline void BasicSound::AttachPlayerHeap(PlayerHeap* heap) { nw4r_snd_BasicSound_AttachPlayerHeap(this, heap); }
inline void BasicSound::DetachPlayerHeap(PlayerHeap* heap) { nw4r_snd_BasicSound_DetachPlayerHeap(this, heap); }
inline void BasicSound::AttachSoundPlayer(SoundPlayer* player) { nw4r_snd_BasicSound_AttachSoundPlayer(this, player); }
inline void BasicSound::DetachSoundPlayer(SoundPlayer* player) { nw4r_snd_BasicSound_DetachSoundPlayer(this, player); }
inline void BasicSound::AttachSoundActor(SoundActor* actor) { nw4r_snd_BasicSound_AttachSoundActor(this, actor); }
inline void BasicSound::DetachSoundActor(SoundActor* actor) { nw4r_snd_BasicSound_DetachSoundActor(this, actor); }
inline void BasicSound::AttachExternalSoundPlayer(ExternalSoundPlayer* player) { nw4r_snd_BasicSound_AttachExternalSoundPlayer(this, player); }
inline void BasicSound::DetachExternalSoundPlayer(ExternalSoundPlayer* player) { nw4r_snd_BasicSound_DetachExternalSoundPlayer(this, player); }
inline int BasicSound::GetVoiceOutCount() const { return nw4r_snd_BasicSound_GetVoiceOutCount(this); }
inline void BasicSound::SetPlayerPriority(int priority) { nw4r_snd_BasicSound_SetPlayerPriority(this, priority); }
inline void BasicSound::SetAmbientInfo(const AmbientInfo& info) { nw4r_snd_BasicSound_SetAmbientInfo(this, info); }
inline int BasicSound::GetAmbientPriority(const AmbientInfo& info, u32 soundId) { return nw4r_snd_BasicSound_GetAmbientPriority(info, soundId); }
inline void BasicSound::SetId(u32 id) { nw4r_snd_BasicSound_SetId(this, id); }
extern "C" {
/* the virtual functions, called for the base class */
void nw4r_snd_BasicSound_Shutdown(BasicSound* self);
void nw4r_snd_BasicSound_InitParam(BasicSound* self);
}
typedef ut::LinkList<BasicSound, 0xE0> BasicSoundPrioList;
typedef ut::LinkList<BasicSound, 0xE8> BasicSoundPlayerPlayList;
typedef ut::LinkList<BasicSound, 0xF0> BasicSoundPlayerPrioList;
typedef ut::LinkList<BasicSound, 0xF8> BasicSoundExtPlayList;

class ExternalSoundPlayer {
public:
    void SetPlayableSoundCount(int count);
    bool AppendSound(BasicSound* sound);
    void RemoveSound(BasicSound* sound);
    bool CanPlaySound(int startPriority);
    int GetPlayingSoundCount() const { return mSoundList.GetSize(); }
    int GetPlayableSoundCount() const { return mPlayableCount; }
    BasicSound* GetLowestPrioritySound() {
        int lowestPriority = BasicSound::PRIORITY_MAX + 1;
        BasicSound* lowest = NULL;
        for (BasicSoundExtPlayList::Iterator it = mSoundList.GetBeginIter(); it != mSoundList.GetEndIter(); ++it) {
            int priority = it->CalcCurrentPlayerPriority();
            if (lowestPriority > priority) {
                lowest = &*it;
                lowestPriority = priority;
            }
        }
        return lowest;
    }
    BasicSoundExtPlayList mSoundList; // 0x0
    int mPlayableCount;               // 0xC
};
extern "C" {
void nw4r_snd_ExternalSoundPlayer_SetPlayableSoundCount(ExternalSoundPlayer* self, int count);
bool nw4r_snd_ExternalSoundPlayer_AppendSound(ExternalSoundPlayer* self, BasicSound* sound);
void nw4r_snd_ExternalSoundPlayer_RemoveSound(ExternalSoundPlayer* self, BasicSound* sound);
bool nw4r_snd_ExternalSoundPlayer_CanPlaySound(ExternalSoundPlayer* self, int startPriority);
}
inline void ExternalSoundPlayer::SetPlayableSoundCount(int count) { nw4r_snd_ExternalSoundPlayer_SetPlayableSoundCount(this, count); }
inline bool ExternalSoundPlayer::AppendSound(BasicSound* sound) { return nw4r_snd_ExternalSoundPlayer_AppendSound(this, sound); }
inline void ExternalSoundPlayer::RemoveSound(BasicSound* sound) { nw4r_snd_ExternalSoundPlayer_RemoveSound(this, sound); }
inline bool ExternalSoundPlayer::CanPlaySound(int startPriority) { return nw4r_snd_ExternalSoundPlayer_CanPlaySound(this, startPriority); }
} // namespace detail

class SoundHandle {
public:
    SoundHandle() : mSound(NULL) {}
    void DetachSound();
    void detail_AttachSoundAsTempHandle(detail::BasicSound* sound);
    void detail_AttachSound(detail::BasicSound* sound);
    detail::BasicSound* mSound; // 0x0
};

typedef ut::LinkList<detail::PlayerHeap, 0x18> PlayerHeapList;
class SoundPlayer {
public:
    void Update();
    void StopAllSound(int frames);
    void PauseAllSound(bool flag, int frames);
    f32 detail_GetRemoteOutVolume(int remote) const;
    void detail_SortPriorityList(detail::BasicSound* sound);
    void detail_SortAllPriorityList();
    bool detail_AppendSound(detail::BasicSound* sound);
    void detail_RemoveSound(detail::BasicSound* sound);
    void SetPlayableSoundCount(int count);
    void detail_SetPlayableSoundLimit(int limit);
    bool detail_CanPlaySound(int startPriority);
    detail::PlayerHeap*detail_AllocPlayerHeap(detail::BasicSound* sound);
    void detail_FreePlayerHeap(detail::BasicSound* sound);
    void detail_AppendPlayerHeap(detail::PlayerHeap* heap);
    int GetPlayingSoundCount() const { return mSoundList.GetSize(); }
    int GetPlayableSoundCount() const { return mPlayableCount; }
    f32 GetVolume() const { return mVolume; }
    f32 GetLpfFreq() const { return mLpfFreq; }
    int GetOutputLine() const { return mOutputLineFlag; }
    f32 GetMainOutVolume() const { return mMainOutVolume; }
    f32 GetMainSend() const { return mMainSend; }
    f32 GetFxSend(int bus) const { return mFxSend[bus]; }
    detail::BasicSound* GetLowestPrioritySound() { return &mPriorityList.GetFront(); }
    void InsertPriorityList(detail::BasicSound* sound) {
        detail::SoundThreadLock lock;
        detail::BasicSoundPlayerPrioList::Iterator it = mPriorityList.GetBeginIter();
        for (; it != mPriorityList.GetEndIter(); ++it) {
            if (sound->CalcCurrentPlayerPriority() < it->CalcCurrentPlayerPriority()) {
                break;
            }
        }
        mPriorityList.Insert(it, sound);
        lock.Unlock();
    }
    void RemovePriorityList(detail::BasicSound* sound) {
        detail::SoundThreadLock lock;
        mPriorityList.Erase(sound);
        lock.Unlock();
    }

    detail::BasicSoundPlayerPlayList mSoundList;    // 0x0
    detail::BasicSoundPlayerPrioList mPriorityList; // 0xC
    PlayerHeapList mHeapList;                       // 0x18
    int mPlayableCount;                             // 0x24
    int mPlayableLimit;                             // 0x28
    f32 mVolume;                                    // 0x2C
    f32 mLpfFreq;                                   // 0x30
    int mOutputLineFlag;                            // 0x34
    f32 mMainOutVolume;                             // 0x38
    f32 mRemoteOutVolume[WPAD_MAX_CONTROLLERS];     // 0x3C
    f32 mMainSend;                                  // 0x4C
    f32 mFxSend[AUX_BUS_NUM];                       // 0x50
};
extern "C" {
void nw4r_snd_SoundPlayer_Update(SoundPlayer* self);
void nw4r_snd_SoundPlayer_StopAllSound(SoundPlayer* self, int frames);
void nw4r_snd_SoundPlayer_PauseAllSound(SoundPlayer* self, bool flag, int frames);
f32 nw4r_snd_SoundPlayer_detail_GetRemoteOutVolume(const SoundPlayer* self, int remote);
void nw4r_snd_SoundPlayer_detail_InsertPriorityList(SoundPlayer* self, detail::BasicSound* sound);
void nw4r_snd_SoundPlayer_detail_SortPriorityList(SoundPlayer* self);
bool nw4r_snd_SoundPlayer_detail_AppendSound(SoundPlayer* self, detail::BasicSound* sound);
void nw4r_snd_SoundPlayer_detail_RemoveSound(SoundPlayer* self, detail::BasicSound* sound);
void nw4r_snd_SoundPlayer_SetPlayableSoundCount(SoundPlayer* self, int count);
void nw4r_snd_SoundPlayer_detail_SetPlayableSoundLimit(SoundPlayer* self, int limit);
bool nw4r_snd_SoundPlayer_detail_CanPlaySound(SoundPlayer* self, int startPriority);
detail::PlayerHeap* nw4r_snd_SoundPlayer_detail_AllocPlayerHeap(SoundPlayer* self, detail::BasicSound* sound);
void nw4r_snd_SoundPlayer_detail_FreePlayerHeap(SoundPlayer* self, detail::BasicSound* sound);
}
inline void SoundPlayer::Update() { nw4r_snd_SoundPlayer_Update(this); }
inline void SoundPlayer::StopAllSound(int frames) { nw4r_snd_SoundPlayer_StopAllSound(this, frames); }
inline void SoundPlayer::PauseAllSound(bool flag, int frames) { nw4r_snd_SoundPlayer_PauseAllSound(this, flag, frames); }
inline f32 SoundPlayer::detail_GetRemoteOutVolume(int remote) const { return nw4r_snd_SoundPlayer_detail_GetRemoteOutVolume(this, remote); }
inline void SoundPlayer::detail_SortPriorityList(detail::BasicSound* sound) { nw4r_snd_SoundPlayer_detail_InsertPriorityList(this, sound); }
inline void SoundPlayer::detail_SortAllPriorityList() { nw4r_snd_SoundPlayer_detail_SortPriorityList(this); }
inline bool SoundPlayer::detail_AppendSound(detail::BasicSound* sound) { return nw4r_snd_SoundPlayer_detail_AppendSound(this, sound); }
inline void SoundPlayer::detail_RemoveSound(detail::BasicSound* sound) { nw4r_snd_SoundPlayer_detail_RemoveSound(this, sound); }
inline void SoundPlayer::SetPlayableSoundCount(int count) { nw4r_snd_SoundPlayer_SetPlayableSoundCount(this, count); }
inline void SoundPlayer::detail_SetPlayableSoundLimit(int limit) { nw4r_snd_SoundPlayer_detail_SetPlayableSoundLimit(this, limit); }
inline bool SoundPlayer::detail_CanPlaySound(int startPriority) { return nw4r_snd_SoundPlayer_detail_CanPlaySound(this, startPriority); }
inline detail::PlayerHeap* SoundPlayer::detail_AllocPlayerHeap(detail::BasicSound* sound) { return nw4r_snd_SoundPlayer_detail_AllocPlayerHeap(this, sound); }
inline void SoundPlayer::detail_FreePlayerHeap(detail::BasicSound* sound) { nw4r_snd_SoundPlayer_detail_FreePlayerHeap(this, sound); }
/* body of SetPlayerPriority, inlined in Stop */
inline void detail::BasicSound::UpdatePlayerPriority(int priority) {
    mPriority = priority;
    if (mSoundPlayer != NULL) {
        mSoundPlayer->detail_SortPriorityList(this);
    }
    OnUpdatePlayerPriority();
}

/* ------------------------------------------------------------------ channels */
namespace detail {
class PoolImpl {
public:
    PoolImpl() : mNext(NULL) {}
    void* mNext; // 0x0
    ulong CreateImpl(void* base, ulong size, ulong stride);
    void DestroyImpl(void* base, ulong size);
    void* AllocImpl();
    void FreeImpl(void* element);
};
template <typename T> class InstancePool : public PoolImpl {
public:
    u32 Create(void* base, u32 size) { return CreateImpl(base, size, sizeof(T)); }
    T* Alloc() {
        void* p = AllocImpl();
        if (p == NULL) {
            return NULL;
        }
        return new (p) T;
    }
    void Free(T* element) {
        if (element != NULL) {
            element->~T();
            FreeImpl(element);
        }
    }
};

struct LfoParam {
    LfoParam() { Init(); }
    void Init();
    f32 depth;  // 0x0
    f32 speed;  // 0x4
    int delay;  // 0x8
    u8 range;   // 0xC
    u8 unkD[3]; // 0xD
};
class Lfo {
public:
    Lfo() : mDelayCounter(0), mCounter(0.0f) {}
    void Reset();
    void Update(int msec);
    f32 GetValue() const;
    LfoParam& GetParam() { return mParam; }
    void SetParam(const LfoParam& param) { mParam = param; }
    LfoParam mParam;   // 0x0
    u32 mDelayCounter; // 0x10
    f32 mCounter;      // 0x14
};
class EnvGenerator {
public:
    enum Status { STATUS_ATTACK, ENVELOPE_HOLD, STATUS_DECAY, STATUS_SUSTAIN, STATUS_RELEASE };
    static const f32 VOLUME_INIT;
    EnvGenerator();
    void Init(f32 startDecibel);
    void Reset(f32 startDecibel);
    f32 GetValue() const;
    void Update(int msec);
    void SetAttack(int attack);
    void SetHold(int hold);
    void SetDecay(int decay);
    void SetSustain(int sustain);
    void SetRelease(int release);
    Status GetStatus() const { return mStatus; }
    void SetStatus(Status status) { mStatus = status; }
    Status mStatus; // 0x0
    u8 unk4[0x18];
};

class Channel {
public:
    enum ChannelCallbackStatus { CALLBACK_STATUS_STOPPED, CALLBACK_STATUS_DROP, CALLBACK_STATUS_FINISH, CALLBACK_STATUS_CANCEL };
    enum LfoTarget { LFO_TARGET_PITCH, LFO_TARGET_VOLUME, LFO_TARGET_PAN };
    typedef void (*ChannelCallback)(Channel* dropChannel, ChannelCallbackStatus status, u32 callbackArg);
    struct FindWaveCallback {
        virtual ~FindWaveCallback() {}
        virtual void at_0xC(u32 waveData) = 0; // 0xC
    };
    enum { SILENCE_VOLUME_MAX = 255, KEY_INIT = 60, ORIGINAL_KEY_INIT = 60, PRIORITY_RELEASE = 1 };

    Channel() : mPauseFlag(false), mActiveFlag(false), mAllocFlag(false), mVoice(NULL) {}
    ~Channel() {}
    void InitParam(ChannelCallback callback, u32 callbackArg);
    void Update(bool periodic);
    void Start(const WaveData& data, int length, u32 offset);
    void Release();
    void NoteOff();
    void Stop();
    void UpdateSweep(int count);
    void SetSweepParam(f32 pitch, int time, bool autoUpdate);
    static void VoiceCallbackFunc(Voice* dropVoice, Voice::VoiceCallbackStatus status, void* callbackArg);
    static Channel*AllocChannel(int channels, int voices, int priority, ChannelCallback callback, u32 callbackArg);
    static void FreeChannel(Channel* channel);
    void SetAttack(int attack) { mEnvelope.SetAttack(attack); }
    void SetHold(int hold) { mEnvelope.SetHold(hold); }
    void SetDecay(int decay) { mEnvelope.SetDecay(decay); }
    void SetSustain(int sustain) { mEnvelope.SetSustain(sustain); }
    void SetRelease(int release) { mEnvelope.SetRelease(release); }
    bool IsRelease() const { return mEnvelope.GetStatus() == EnvGenerator::STATUS_RELEASE; }
    void SetLfoParam(const LfoParam& param) { mLfo.SetParam(param); }
    void SetLfoTarget(LfoTarget target) { mLfoTarget = target; }
    void Pause(bool pause) {
        mPauseFlag = pause;
        mVoice->Pause(pause);
    }
    void SetReleasePriorityFix(bool fix) { mReleasePriorityFixFlag = fix; }
    bool IsPause() const { return mPauseFlag != false; }
    bool IsActive() const { return mActiveFlag; }
    bool IsAutoUpdateSweep() const { return mAutoSweep; }
    void SetUserVolume(f32 volume) { mUserVolume = volume; }
    void SetUserPitch(f32 pitch) { mUserPitch = pitch; }
    void SetUserPitchRatio(f32 ratio) { mUserPitchRatio = ratio; }
    void SetUserPan(f32 pan) { mUserPan = pan; }
    void SetUserSurroundPan(f32 pan) { mUserSurroundPan = pan; }
    void SetUserLpfFreq(f32 freq) { mUserLpfFreq = freq; }
    void SetRemoteFilter(int filter) { mRemoteFilter = filter; }
    void SetOutputLine(int flag) { mOutputLineFlag = flag; }
    void SetMainOutVolume(f32 volume) { mMainOutVolume = volume; }
    void SetMainSend(f32 send) { mMainSend = send; }
    void SetFxSend(AuxBus bus, f32 send) { mFxSend[bus] = send; }
    void SetRemoteOutVolume(int remote, f32 volume) { mRemoteOutVolume[remote] = volume; }
    void SetRemoteSend(int remote, f32 send) { mRemoteSend[remote] = send; }
    void SetRemoteFxSend(int remote, f32 send) { mRemoteFxSend[remote] = send; }
    void SetInitVolume(f32 volume) { mInitVolume = volume; }
    void SetInitPan(f32 pan) { mInitPan = pan; }
    void SetInitSurroundPan(f32 pan) { mInitSurroundPan = pan; }
    void SetTune(f32 tune) { mTune = tune; }
    void SetSilence(bool silence, int fadeTime) { mSilenceVolume.SetTarget(silence ? 0 : SILENCE_VOLUME_MAX, fadeTime); }
    void SetKey(int key) { mKey = key; }
    void UseFindWaveCallback(FindWaveCallback* callback, u32 waveData) {
        findWaveCallback_ = callback;
        mWaveData = waveData;
    }
    void SetOriginalKey(int key) { mOriginalKey = key; }
    s32 GetLength() const { return mLength; }
    void SetLength(s32 length) { mLength = length; }
    void SetPanMode(PanMode mode) { mPanMode = mode; }
    void SetPanCurve(PanCurve curve) { mPanCurve = curve; }
    void SetVoiceOutParam(int voice, const VoiceOutParam& param) { mVoice->SetVoiceOutParam(voice, param); }
    int SubstituteId() const { return mAlternateAssignId; }
    Channel* GetNextTrackChannel() const { return mNextLink; }
    void SetNextTrackChannel(Channel* channel) { mNextLink = channel; }
    void UpdateSweepInline(int count) {
        mSweepCounter += count;
        if (mSweepCounter > mSweepLength) {
            mSweepCounter = mSweepLength;
        }
    }
    void StopInline(); /* body of Stop, for Update */
    f32 GetSweepValue() const {
        if (mSweepPitch == 0.0f) {
            return 0.0f;
        }
        if (mSweepCounter >= mSweepLength) {
            return 0.0f;
        }
        f32 sweep = mSweepPitch;
        sweep *= mSweepLength - mSweepCounter;
        sweep /= mSweepLength;
        return sweep;
    }

    EnvGenerator mEnvelope;       // 0x0
    Lfo mLfo;                     // 0x1C
    u8 mLfoTarget;                // 0x34
    bool mPauseFlag;              // 0x35
    bool mActiveFlag;             // 0x36
    bool mAllocFlag;              // 0x37
    bool mAutoSweep;              // 0x38
    bool mReleasePriorityFixFlag; // 0x39
    u8 mIgnoreNoteOffFlag;        // 0x3A
    f32 mUserVolume;              // 0x3C
    f32 mUserPitchRatio;          // 0x40
    f32 mUserPan;                 // 0x44
    f32 mUserSurroundPan;         // 0x48
    f32 mUserLpfFreq;             // 0x4C
    int mRemoteFilter;            // 0x50
    int mOutputLineFlag;          // 0x54
    f32 mMainOutVolume;           // 0x58
    f32 mMainSend;                // 0x5C
    f32 mFxSend[AUX_BUS_NUM];     // 0x60
    f32 mRemoteOutVolume[WPAD_MAX_CONTROLLERS]; // 0x6C
    f32 mRemoteSend[WPAD_MAX_CONTROLLERS];      // 0x7C
    f32 mRemoteFxSend[WPAD_MAX_CONTROLLERS];    // 0x8C
    f32 mUserPitch;                    // 0x9C
    f32 mSweepPitch;                   // 0xA0
    int mSweepCounter;                 // 0xA4
    int mSweepLength;                  // 0xA8
    f32 mInitVolume;                   // 0xAC
    f32 mInitPan;                      // 0xB0
    f32 mInitSurroundPan;              // 0xB4
    f32 mTune;                         // 0xB8
    MoveValue<u8, u16> mSilenceVolume; // 0xBC
    int mKey;                          // 0xC4
    int mOriginalKey;                  // 0xC8
    int mLength;                       // 0xCC
    PanMode mPanMode;                  // 0xD0
    PanCurve mPanCurve;                // 0xD4
    int mAlternateAssignId;            // 0xD8
    ChannelCallback mCallback;         // 0xDC
    u32 mCallbackData;                 // 0xE0
    FindWaveCallback* findWaveCallback_; // 0xE4
    u32 mWaveData;                     // 0xE8
    Voice* mVoice;                     // 0xEC
    Channel* mNextLink;                // 0xF0
    ut::LinkListNode mNode;            // 0xF4
};
extern "C" {
void nw4r_snd_Channel_InitParam(Channel* self, Channel::ChannelCallback callback, u32 callbackArg);
void nw4r_snd_Channel_Update(Channel* self, bool periodic);
void nw4r_snd_Channel_Start(Channel* self, const WaveData& data, int length, u32 offset);
void nw4r_snd_Channel_Release(Channel* self);
void nw4r_snd_Channel_NoteOff(Channel* self);
void nw4r_snd_Channel_Stop(Channel* self);
void nw4r_snd_Channel_UpdateSweep(Channel* self, int count);
void nw4r_snd_Channel_SetSweepParam(Channel* self, f32 pitch, int time, bool autoUpdate);
void nw4r_snd_Channel_VoiceCallbackFunc(Voice* dropVoice, Voice::VoiceCallbackStatus status, void* callbackArg);
Channel* nw4r_snd_Channel_AllocChannel(int channels, int voices, int priority, Channel::ChannelCallback callback, u32 callbackArg);
void nw4r_snd_Channel_FreeChannel(Channel* channel);
}
inline void Channel::InitParam(ChannelCallback callback, u32 callbackArg) { nw4r_snd_Channel_InitParam(this, callback, callbackArg); }
inline void Channel::Update(bool periodic) { nw4r_snd_Channel_Update(this, periodic); }
inline void Channel::Start(const WaveData& data, int length, u32 offset) { nw4r_snd_Channel_Start(this, data, length, offset); }
inline void Channel::Release() { nw4r_snd_Channel_Release(this); }
inline void Channel::NoteOff() { nw4r_snd_Channel_NoteOff(this); }
inline void Channel::Stop() { nw4r_snd_Channel_Stop(this); }
inline void Channel::UpdateSweep(int count) { nw4r_snd_Channel_UpdateSweep(this, count); }
inline void Channel::SetSweepParam(f32 pitch, int time, bool autoUpdate) { nw4r_snd_Channel_SetSweepParam(this, pitch, time, autoUpdate); }
inline void Channel::VoiceCallbackFunc(Voice* dropVoice, Voice::VoiceCallbackStatus status, void* callbackArg) { nw4r_snd_Channel_VoiceCallbackFunc(dropVoice, status, callbackArg); }
inline Channel* Channel::AllocChannel(int channels, int voices, int priority, ChannelCallback callback, u32 callbackArg) { return nw4r_snd_Channel_AllocChannel(channels, voices, priority, callback, callbackArg); }
inline void Channel::FreeChannel(Channel* channel) { nw4r_snd_Channel_FreeChannel(channel); }
typedef ut::LinkList<Channel, 0xF4> ChannelList;

class ChannelManager {
public:
    static ChannelManager& GetInstance() {
        static ChannelManager instance;
        return instance;
    }
    ChannelManager() : mInitialized(false), mChannelCount(0) {}
    ~ChannelManager();
    static u32 GetRequiredMemSize();
    void Setup(void* work, u32 workSize);
    void UpdateAllChannel();
    Channel* Alloc() {
        Channel* channel = mPool.Alloc();
        mChannelList.PushBack(channel);
        return channel;
    }
    void Free(Channel* channel) {
        mChannelList.Erase(channel);
        mPool.Free(channel);
    }
    InstancePool<Channel> mPool; // 0x0
    ChannelList mChannelList;    // 0x4
    bool mInitialized;           // 0x10
    u32 mChannelCount;           // 0x14
    void* mMem;                  // 0x18
    u32 mMemSize;                // 0x1C
};
extern "C" {
u32 nw4r_snd_ChannelManager_GetRequiredMemSize(void);
void nw4r_snd_ChannelManager_Setup(ChannelManager* self, void* work, u32 workSize);
void nw4r_snd_ChannelManager_UpdateAllChannel(ChannelManager* self);
}
inline u32 ChannelManager::GetRequiredMemSize() { return nw4r_snd_ChannelManager_GetRequiredMemSize(); }
inline void ChannelManager::Setup(void* work, u32 workSize) { nw4r_snd_ChannelManager_Setup(this, work, workSize); }
inline void ChannelManager::UpdateAllChannel() { nw4r_snd_ChannelManager_UpdateAllChannel(this); }
inline void Channel::StopInline() {
    if (mVoice == NULL) {
        return;
    }
    mVoice->Stop();
    mVoice->Free();
    mVoice = NULL;
    mPauseFlag = false;
    mActiveFlag = false;
    if (mCallback != NULL) {
        mCallback(this, CALLBACK_STATUS_STOPPED, mCallbackData);
    }
    if (findWaveCallback_ != NULL) {
        findWaveCallback_->at_0xC(mWaveData);
    }
    if (mAllocFlag) {
        mAllocFlag = false;
        ChannelManager::GetInstance().Free(this);
    }
}

/* ------------------------------------------------------------------ sequence tracks */
class SeqPlayer;
class SeqTrack;
struct NoteOnInfo {
    int prgNo;                                // 0x0
    int key;                                  // 0x4
    int velocity;                             // 0x8
    int length;                               // 0xC
    int initPan;                              // 0x10
    int priority;                             // 0x14
    int voiceOutCount;                        // 0x18
    Channel::ChannelCallback channelCallback; // 0x1C
    u32 channelCallbackData;                  // 0x20
};
class NoteOnCallback {
public:
    virtual ~NoteOnCallback() {}                                                          // 0x8
    virtual Channel* NoteOn(SeqPlayer* player, int bankNo, const NoteOnInfo& info) = 0; // 0xC
};
class SeqTrackAllocator {
public:
    virtual ~SeqTrackAllocator() {}                   // 0x8
    virtual SeqTrack* AllocTrack(SeqPlayer* player) = 0; // 0xC
    virtual void FreeTrack(SeqTrack* track) = 0;      // 0x10
    virtual int GetAllocatableTrackCount() const = 0; // 0x14
};
enum SeqMute { MUTE_OFF, MUTE_NO_STOP, MUTE_RELEASE, MUTE_STOP };
enum ParseResult { PARSE_RESULT_CONTINUE, PARSE_RESULT_FINISH };

class SeqTrack {
public:
    static const int VARIABLE_NUM = 16;
    static const int MAX_NESTED_CALLS = 6;
    enum { DEFAULT_PRIORITY = 64, DEFAULT_BENDRANGE = 2, DEFAULT_PORTA_KEY = 60, DEFAULT_VARIABLE_VALUE = -1 };
    struct ParserTrackParam {
        const u8* baseAddr;             // 0x0 (track 0x50)
        const u8* currentAddr;          // 0x4
        bool cmpFlag;                   // 0x8 (track 0x58)
        bool noteWaitFlag;              // 0x9
        bool tieFlag;                   // 0xA
        bool oneNoteAtATime;            // 0xB
        const u8* callStack[MAX_NESTED_CALLS]; // 0xC
        u8 callStackDepth;              // 0x24 (track 0x74)
        s32 wait;                       // 0x28
        bool muteFlag;                  // 0x2C (track 0x7C)
        bool silenceFlag;               // 0x2D
        bool noteFinishWait;            // 0x2E
        bool portaFlag;                 // 0x2F
        bool damperFlag;                // 0x30
        int bankNo;                     // 0x34 (track 0x84)
        int prgNo;                      // 0x38
        LfoParam lfoParam;              // 0x3C
        u8 lfoTarget;                   // 0x4C
        f32 sweepPitch;                 // 0x50 (track 0xA0)
        MoveValue<u8, s16> volume;      // 0x54
        MoveValue<s8, s16> pan;         // 0x5A
        MoveValue<s8, s16> surroundPan; // 0x60 (track 0xB0)
        u8 volume2;                     // 0x66
        u8 velocityRange;               // 0x67
        s8 pitchBend;                   // 0x68
        u8 bendRange;                   // 0x69
        s8 initPan;                     // 0x6A
        s8 transpose;                   // 0x6B
        u8 priority;                    // 0x6C
        u8 portaKey;                    // 0x6D
        u8 portaTime;                   // 0x6E
        u8 attack;                      // 0x6F
        u8 decay;                       // 0x70 (track 0xC0)
        u8 sustain;                     // 0x71
        u8 release;                     // 0x72
        s16 holdTime;                    // 0x74
        u8 mainSend;                    // 0x76
        u8 fxSend[AUX_BUS_NUM];         // 0x77
        u8 lpfFreq;                     // 0x7A
    };
    SeqTrack();
    virtual ~SeqTrack();                          // 0x8
    virtual ParseResult Parse(bool doNoteOn) = 0; // 0xC
    void SetPlayerTrackNo(int no);
    void InitParam();
    void SetSeqData(const void* base, s32 offset);
    void Open();
    void Close();
    void UpdateChannelLength();
    int ParseNextTick(bool doNoteOn);
    void ReleaseAllChannel(int release);
    void PauseAllChannel(bool flag);
    void UpdateChannelParam();
    void FreeAllChannel();
    static void ChannelCallbackFunc(Channel* dropChannel, Channel::ChannelCallbackStatus status, u32 callbackArg);
    void SetMute(SeqMute mute);
    volatile s16*GetVariablePtr(int idx);
    Channel*NoteOn(int key, int velocity, s32 length, bool tie);
    bool IsOpened() const { return mOpenFlag; }
    u8 GetPlayerTrackNo() const { return mPlayerTrackNo; }
    ParserTrackParam& GetParserTrackParam() { return mParserTrackParam; }
    SeqPlayer* GetSeqPlayer() { return mPlayer; }
    void SetSeqPlayer(SeqPlayer* player) { mPlayer = player; }
    Channel* GetLastChannel() const { return mChannelList; }
    /* bodies of the functions above, for the places where the compiler put them inline */
    void ReleaseAllChannelInline(int release) {
        SoundThreadLock lock;
        UpdateChannelParam();
        for (Channel* channel = mChannelList; channel != NULL; channel = channel->GetNextTrackChannel()) {
            if (channel->IsActive()) {
                if (release >= 0) {
                    channel->SetRelease(static_cast<u8>(release));
                }
                channel->Release();
            }
        }
        lock.Unlock();
    }
    void FreeAllChannelInline() {
        SoundThreadLock lock;
        for (Channel* channel = mChannelList; channel != NULL; channel = channel->GetNextTrackChannel()) {
            Channel::FreeChannel(channel);
        }
        mChannelList = NULL;
        lock.Unlock();
    }
    void StopAllChannel() {
        SoundThreadLock lock;
        for (Channel* channel = mChannelList; channel != NULL; channel = channel->GetNextTrackChannel()) {
            Channel::FreeChannel(channel);
            channel->Stop();
        }
        mChannelList = NULL;
        lock.Unlock();
    }
    void CloseInline() {
        SoundThreadLock lock;
        ReleaseAllChannelInline(-1);
        FreeAllChannelInline();
        mOpenFlag = false;
        lock.Unlock();
    }
    void AddChannel(Channel* channel) {
        SoundThreadLock lock;
        channel->SetNextTrackChannel(mChannelList);
        mChannelList = channel;
        lock.Unlock();
    }

    u8 mPlayerTrackNo;                          // 0x4
    bool mOpenFlag;                             // 0x5
    f32 mExtVolume;                             // 0x8
    f32 mExtPitch;                              // 0xC
    f32 mExtPan;                                // 0x10
    f32 mExtSurroundPan;                        // 0x14
    f32 mPanRange;                              // 0x18
    f32 mExtLpfFreq;                            // 0x1C
    f32 mExtMainSend;                           // 0x20
    f32 mExtFxSend[AUX_BUS_NUM];                // 0x24
    f32 mExtRemoteSend[WPAD_MAX_CONTROLLERS];   // 0x30
    f32 mExtRemoteFxSend[WPAD_MAX_CONTROLLERS]; // 0x40
    ParserTrackParam mParserTrackParam;         // 0x50
    volatile s16 mTrackVariable[VARIABLE_NUM];  // 0xCC
    SeqPlayer* mPlayer;                         // 0xEC
    Channel* mChannelList;                      // 0xF0
};
extern "C" {
void nw4r_snd_SeqTrack_SetPlayerTrackNo(SeqTrack* self, int no);
void nw4r_snd_SeqTrack_InitParam(SeqTrack* self);
void nw4r_snd_SeqTrack_SetSeqData(SeqTrack* self, const void* base, s32 offset);
void nw4r_snd_SeqTrack_Open(SeqTrack* self);
void nw4r_snd_SeqTrack_Close(SeqTrack* self);
void nw4r_snd_SeqTrack_UpdateChannelLength(SeqTrack* self);
int nw4r_snd_SeqTrack_ParseNextTick(SeqTrack* self, bool doNoteOn);
void nw4r_snd_SeqTrack_ReleaseAllChannel(SeqTrack* self, int release);
void nw4r_snd_SeqTrack_PauseAllChannel(SeqTrack* self, bool flag);
void nw4r_snd_SeqTrack_UpdateChannelParam(SeqTrack* self);
void nw4r_snd_SeqTrack_FreeAllChannel(SeqTrack* self);
void nw4r_snd_SeqTrack_ChannelCallbackFunc(Channel* dropChannel, Channel::ChannelCallbackStatus status, u32 callbackArg);
void nw4r_snd_SeqTrack_SetMute(SeqTrack* self, SeqMute mute);
volatile s16* nw4r_snd_SeqTrack_GetVariablePtr(SeqTrack* self, int idx);
Channel* nw4r_snd_SeqTrack_NoteOn(SeqTrack* self, int key, int velocity, s32 length, bool tie);
}
inline void SeqTrack::SetPlayerTrackNo(int no) { nw4r_snd_SeqTrack_SetPlayerTrackNo(this, no); }
inline void SeqTrack::InitParam() { nw4r_snd_SeqTrack_InitParam(this); }
inline void SeqTrack::SetSeqData(const void* base, s32 offset) { nw4r_snd_SeqTrack_SetSeqData(this, base, offset); }
inline void SeqTrack::Open() { nw4r_snd_SeqTrack_Open(this); }
inline void SeqTrack::Close() { nw4r_snd_SeqTrack_Close(this); }
inline void SeqTrack::UpdateChannelLength() { nw4r_snd_SeqTrack_UpdateChannelLength(this); }
inline int SeqTrack::ParseNextTick(bool doNoteOn) { return nw4r_snd_SeqTrack_ParseNextTick(this, doNoteOn); }
inline void SeqTrack::ReleaseAllChannel(int release) { nw4r_snd_SeqTrack_ReleaseAllChannel(this, release); }
inline void SeqTrack::PauseAllChannel(bool flag) { nw4r_snd_SeqTrack_PauseAllChannel(this, flag); }
inline void SeqTrack::UpdateChannelParam() { nw4r_snd_SeqTrack_UpdateChannelParam(this); }
inline void SeqTrack::FreeAllChannel() { nw4r_snd_SeqTrack_FreeAllChannel(this); }
inline void SeqTrack::ChannelCallbackFunc(Channel* dropChannel, Channel::ChannelCallbackStatus status, u32 callbackArg) { nw4r_snd_SeqTrack_ChannelCallbackFunc(dropChannel, status, callbackArg); }
inline void SeqTrack::SetMute(SeqMute mute) { nw4r_snd_SeqTrack_SetMute(this, mute); }
inline volatile s16* SeqTrack::GetVariablePtr(int idx) { return nw4r_snd_SeqTrack_GetVariablePtr(this, idx); }
inline Channel* SeqTrack::NoteOn(int key, int velocity, s32 length, bool tie) { return nw4r_snd_SeqTrack_NoteOn(this, key, velocity, length, tie); }

/* ------------------------------------------------------------------ sequence player */
extern "C" {
extern volatile s16 nw4r_snd_SeqPlayer_mGlobalVariable[16];
}
struct UserCommandValues {
    volatile s16* songValues;  // 0x0
    volatile s16* globalVariable; // 0x4
    volatile s16* trackValues;  // 0x8
    bool cmpFlag;                 // 0xC
};
typedef void (*SeqUserprocCallback)(u16 procId, UserCommandValues* param, void* arg);

class SeqPlayer : public BasicPlayer, public DisposeCallback, public SoundThread::PlayerCallback {
public:
    static const int LOCAL_VARIABLE_NUM = 16;
    static const int GLOBAL_VARIABLE_NUM = 16;
    static const int VARIABLE_NUM = 32;
    static const int TRACK_NUM = 16;
    static const int MAX_SKIP_TICK_PER_FRAME = 768;
    enum { DEFAULT_TEMPO = 120, DEFAULT_TIMEBASE = 48, DEFAULT_PRIORITY = 64, DEFAULT_VARIABLE_VALUE = -1 };
    enum OffsetType { OFFSET_TYPE_TICK, OFFSET_TYPE_MILLISEC };
    enum SetupResult { SETUP_SUCCESS, SETUP_ERR_CANNOT_ALLOCATE_TRACK, SETUP_ERR_UNKNOWN };
    struct ParserPlayerParam {
        u8 volume;                // 0x0
        u8 priority;              // 0x1
        u8 timebase;              // 0x2
        u16 tempo;                // 0x4
        NoteOnCallback* callback; // 0x8
    };
    SeqPlayer();
    virtual ~SeqPlayer();                                               // 0x8
    virtual bool Start();                                               // 0xC
    virtual void Stop();                                                // 0x10
    virtual void Pause(bool flag);                                      // 0x14
    virtual bool IsActive() const { return mActiveFlag; }               // 0x18
    virtual bool IsStarted() const { return mStartedFlag; }             // 0x1C
    virtual bool IsPause() const { return mPauseFlag; }                 // 0x20
    virtual void InvalidateData(const void* start, const void* end);    // 0x50
    virtual void InvalidateWaveData(const void* start, const void* end) {} // 0x54
    virtual void ChannelCallback(Channel* channel) {}                   // 0x58
    virtual void OnUpdateFrameSoundThread() { Update(); }               // 0x5C
    virtual void OnShutdownSoundThread() { Stop(); }                    // 0x60
    void InitParam(int voices, NoteOnCallback* callback);
    SetupResult Setup(SeqTrackAllocator* allocator, u32 allocTrackFlags, int voices, NoteOnCallback* callback);
    void SetSeqData(const void* base, s32 offset);
    void Skip(OffsetType type, int offset);
    void SetChannelPriority(int priority);
    void SetReleasePriorityFix(bool flag);
    void SetSeqUserprocCallback(SeqUserprocCallback callback, void* arg);
    void CallSeqUserprocCallback(u16 procId, SeqTrack* track);
    SeqTrack*GetPlayerTrack(int idx);
    int ParseNextTick(bool doNoteOn);
    volatile s16*GetVariablePtr(int idx);
    void Update();
    void UpdateTick(int msec);
    void SkipTick();
    Channel*NoteOn(int bankNo, const NoteOnInfo& info);
    bool IsReleasePriorityFix() const { return mReleasePriorityFixFlag; }
    f32 GetPanRange() const { return mPanRange; }
    f32 GetBaseTempo() const { return mTempoRatio * (mParserParam.timebase * mParserParam.tempo) / 60000.0f; }
    int GetVoiceOutCount() const { return mVoiceOutCount; }
    ParserPlayerParam& GetParserPlayerParam() { return mParserParam; }
    /* small functions that the compiler put inline in all their callers */
    SeqTrack* PlayerTrack(int idx) {
        if (idx > TRACK_NUM - 1) {
            return NULL;
        }
        return mTracks[idx];
    }
    void CloseTrack(int idx) {
        SoundThreadLock lock;
        SeqTrack* track = PlayerTrack(idx);
        if (track == NULL) {
            lock.Unlock();
            return;
        }
        track->Close();
        mSeqTrackAllocator->FreeTrack(mTracks[idx]);
        mTracks[idx] = NULL;
        lock.Unlock();
    }
    void SetPlayerTrack(int idx, SeqTrack* track) {
        SoundThreadLock lock;
        if (idx > TRACK_NUM - 1) {
            lock.Unlock();
            return;
        }
        mTracks[idx] = track;
        track->SetPlayerTrackNo(idx);
        lock.Unlock();
    }
    void FinishPlayer() {
        SoundThreadLock lock;
        if (mStartedFlag) {
            SoundThread::GetInstance().UnregisterPlayerCallback(this);
            mStartedFlag = false;
        }
        if (mActiveFlag) {
            DisposeCallbackManager::GetInstance().UnregisterDisposeCallback(this);
            mActiveFlag = false;
        }
        for (int i = 0; i < TRACK_NUM; i++) {
            CloseTrack(i);
        }
        lock.Unlock();
    }
    void StopInline() {
        SoundThreadLock lock;
        FinishPlayer();
        lock.Unlock();
    }
    void UpdateChannelParam() {
        SoundThreadLock lock;
        for (int i = 0; i < TRACK_NUM; i++) {
            SeqTrack* track = PlayerTrack(i);
            if (track != NULL) {
                track->UpdateChannelParam();
            }
        }
        lock.Unlock();
    }

    bool mActiveFlag;                                // 0xE8
    bool mStartedFlag;                               // 0xE9
    bool mPauseFlag;                                 // 0xEA
    bool mReleasePriorityFixFlag;                    // 0xEB
    f32 mPanRange;                                   // 0xEC
    f32 mTempoRatio;                                 // 0xF0
    f32 mTickFraction;                               // 0xF4
    u32 mSkipTickCounter;                            // 0xF8
    f32 mSkipTimeCounter;                            // 0xFC
    int mVoiceOutCount;                              // 0x100
    ParserPlayerParam mParserParam;                  // 0x104
    SeqTrackAllocator* mSeqTrackAllocator;           // 0x110
    SeqUserprocCallback userCommandCallback_;        // 0x114
    void* userCommandArg_;                   // 0x118
    SeqTrack* mTracks[TRACK_NUM];                    // 0x11C
    volatile s16 mLocalVariable[LOCAL_VARIABLE_NUM]; // 0x15C
    u32 mTickCounter;                                // 0x17C
};
extern "C" {
void nw4r_snd_SeqPlayer_InitParam(SeqPlayer* self, int voices, NoteOnCallback* callback);
SeqPlayer::SetupResult nw4r_snd_SeqPlayer_Setup(SeqPlayer* self, SeqTrackAllocator* allocator, u32 allocTrackFlags, int voices, NoteOnCallback* callback);
void nw4r_snd_SeqPlayer_SetSeqData(SeqPlayer* self, const void* base, s32 offset);
void nw4r_snd_SeqPlayer_Skip(SeqPlayer* self, SeqPlayer::OffsetType type, int offset);
void nw4r_snd_SeqPlayer_SetChannelPriority(SeqPlayer* self, int priority);
void nw4r_snd_SeqPlayer_SetReleasePriorityFix(SeqPlayer* self, bool flag);
void nw4r_snd_SeqPlayer_SetSeqUserprocCallback(SeqPlayer* self, SeqUserprocCallback callback, void* arg);
void nw4r_snd_SeqPlayer_CallSeqUserprocCallback(SeqPlayer* self, u16 procId, SeqTrack* track);
SeqTrack* nw4r_snd_SeqPlayer_GetPlayerTrack(SeqPlayer* self, int idx);
int nw4r_snd_SeqPlayer_ParseNextTick(SeqPlayer* self, bool doNoteOn);
volatile s16* nw4r_snd_SeqPlayer_GetVariablePtr(SeqPlayer* self, int idx);
void nw4r_snd_SeqPlayer_Update(SeqPlayer* self);
void nw4r_snd_SeqPlayer_UpdateTick(SeqPlayer* self, int msec);
void nw4r_snd_SeqPlayer_SkipTick(SeqPlayer* self);
Channel* nw4r_snd_SeqPlayer_NoteOn(SeqPlayer* self, int bankNo, const NoteOnInfo& info);
}
inline void SeqPlayer::InitParam(int voices, NoteOnCallback* callback) { nw4r_snd_SeqPlayer_InitParam(this, voices, callback); }
inline SeqPlayer::SetupResult SeqPlayer::Setup(SeqTrackAllocator* allocator, u32 allocTrackFlags, int voices, NoteOnCallback* callback) { return nw4r_snd_SeqPlayer_Setup(this, allocator, allocTrackFlags, voices, callback); }
inline void SeqPlayer::SetSeqData(const void* base, s32 offset) { nw4r_snd_SeqPlayer_SetSeqData(this, base, offset); }
inline void SeqPlayer::Skip(OffsetType type, int offset) { nw4r_snd_SeqPlayer_Skip(this, type, offset); }
inline void SeqPlayer::SetChannelPriority(int priority) { nw4r_snd_SeqPlayer_SetChannelPriority(this, priority); }
inline void SeqPlayer::SetReleasePriorityFix(bool flag) { nw4r_snd_SeqPlayer_SetReleasePriorityFix(this, flag); }
inline void SeqPlayer::SetSeqUserprocCallback(SeqUserprocCallback callback, void* arg) { nw4r_snd_SeqPlayer_SetSeqUserprocCallback(this, callback, arg); }
inline void SeqPlayer::CallSeqUserprocCallback(u16 procId, SeqTrack* track) { nw4r_snd_SeqPlayer_CallSeqUserprocCallback(this, procId, track); }
inline SeqTrack* SeqPlayer::GetPlayerTrack(int idx) { return nw4r_snd_SeqPlayer_GetPlayerTrack(this, idx); }
inline int SeqPlayer::ParseNextTick(bool doNoteOn) { return nw4r_snd_SeqPlayer_ParseNextTick(this, doNoteOn); }
inline volatile s16* SeqPlayer::GetVariablePtr(int idx) { return nw4r_snd_SeqPlayer_GetVariablePtr(this, idx); }
inline void SeqPlayer::Update() { nw4r_snd_SeqPlayer_Update(this); }
inline void SeqPlayer::UpdateTick(int msec) { nw4r_snd_SeqPlayer_UpdateTick(this, msec); }
inline void SeqPlayer::SkipTick() { nw4r_snd_SeqPlayer_SkipTick(this); }
inline Channel* SeqPlayer::NoteOn(int bankNo, const NoteOnInfo& info) { return nw4r_snd_SeqPlayer_NoteOn(this, bankNo, info); }
} // namespace detail

/* ------------------------------------------------------------------ wave sound player */
namespace detail {
struct WaveSoundInfo {
    f32 pitch;      // 0x0
    u8 pan;         // 0x4
    u8 surroundPan; // 0x5
    u8 fxSendA;     // 0x6
    u8 fxSendB;     // 0x7
    u8 fxSendC;     // 0x8
    u8 mainSend;    // 0x9
};
struct WaveSoundNoteInfo {
    s32 waveIndex;  // 0x0
    u8 attack;      // 0x4
    u8 hold;        // 0x5
    u8 decay;       // 0x6
    u8 sustain;     // 0x7
    u8 release;     // 0x8
    u8 originalKey; // 0x9
    u8 pan;         // 0xA
    u8 surroundPan; // 0xB
    u8 volume;      // 0xC
    f32 pitch;      // 0x10
};

class WsdPlayer : public BasicPlayer, public DisposeCallback, public SoundThread::PlayerCallback {
public:
    class WsdCallback {
    public:
        virtual ~WsdCallback() {} // 0x8
        virtual bool GetWaveSoundData(WaveSoundInfo* soundInfo, WaveSoundNoteInfo* noteInfo, WaveData* waveData, const void* wsdData,
                                      int index, int noteIndex, u32 callbackArg) const = 0; // 0xC
    };
    enum StartOffsetType { START_OFFSET_TYPE_SAMPLE, START_OFFSET_TYPE_MILLISEC };
    enum { DEFAULT_PRIORITY = 64 };

    WsdPlayer();
    virtual bool Start();                                                  // 0xC
    virtual void Stop();                                                   // 0x10
    virtual void Pause(bool flag);                                         // 0x14
    virtual bool IsActive() const { return mActiveFlag != 0; }             // 0x18
    virtual bool IsStarted() const { return mStartedFlag != 0; }           // 0x1C
    virtual bool IsPause() const { return mPauseFlag != 0; }               // 0x20
    virtual void InvalidateData(const void* start, const void* end);       // 0x50
    virtual void InvalidateWaveData(const void* start, const void* end) {} // 0x54
    virtual void OnUpdateFrameSoundThread() { Update(); }                  // 0x58
    virtual void OnShutdownSoundThread() { Stop(); }                       // 0x5C
    void InitParam(int voices, const WsdCallback* callback, u32 callbackArg);
    bool Prepare(const void* wsdData, int index, StartOffsetType startType, int startOffset, int voices, const WsdCallback* callback, u32 callbackArg);
    void SetChannelPriority(int priority);
    void SetReleasePriorityFix(bool flag);
    void Update();
    bool StartChannel(const WsdCallback* callback, u32 callbackArg);
    void UpdateChannel();
    static void ChannelCallbackFunc(Channel* dropChannel, Channel::ChannelCallbackStatus status, u32 callbackArg);
    f32 GetPanRange() const { return mPanRange; }
    int GetVoiceOutCount() const { return mVoiceOutCount; }
    int GetChannelPriority() const { return mPriority; }
    const void* GetWsdDataAddress() const { return mWsdData; }
    bool IsChannelActive() const { return mChannel != NULL && mChannel->IsActive(); }
    void CloseChannel() {
        SoundThreadLock lock;
        if (IsChannelActive()) {
            UpdateChannel();
            mChannel->Release();
        }
        if (mChannel != NULL) {
            Channel::FreeChannel(mChannel);
        }
        mChannel = NULL;
        lock.Unlock();
    }
    void FinishPlayer() {
        SoundThreadLock lock;
        if (mStartedFlag) {
            SoundThread::GetInstance().UnregisterPlayerCallback(this);
            mStartedFlag = false;
        }
        if (mActiveFlag) {
            DisposeCallbackManager::GetInstance().UnregisterDisposeCallback(this);
            mActiveFlag = false;
        }
        CloseChannel();
        lock.Unlock();
    }

    bool mActiveFlag;                 // 0xE8
    bool mStartedFlag;                // 0xE9
    bool mPauseFlag;                  // 0xEA
    bool mWavePlayFlag;               // 0xEB
    bool mReleasePriorityFixFlag;     // 0xEC
    f32 mPanRange;                    // 0xF0
    int mVoiceOutCount;               // 0xF4
    u8 mPriority;                     // 0xF8
    const WsdCallback* mCallback;     // 0xFC
    u32 mCallbackData;                // 0x100
    const void* mWsdData;             // 0x104
    int mWsdIndex;                    // 0x108
    StartOffsetType mStartOffsetType; // 0x10C
    int mStartOffset;                 // 0x110
    LfoParam mLfoParam;               // 0x114
    WaveSoundInfo mWaveSoundInfo;     // 0x124
    Channel* mChannel;                // 0x130
};
extern "C" {
void nw4r_snd_WsdPlayer_InitParam(WsdPlayer* self, int voices, const WsdPlayer::WsdCallback* callback, u32 callbackArg);
bool nw4r_snd_WsdPlayer_Prepare(WsdPlayer* self, const void* wsdData, int index, WsdPlayer::StartOffsetType startType, int startOffset, int voices, const WsdPlayer::WsdCallback* callback, u32 callbackArg);
void nw4r_snd_WsdPlayer_SetChannelPriority(WsdPlayer* self, int priority);
void nw4r_snd_WsdPlayer_SetReleasePriorityFix(WsdPlayer* self, bool flag);
void nw4r_snd_WsdPlayer_Update(WsdPlayer* self);
bool nw4r_snd_WsdPlayer_StartChannel(WsdPlayer* self, const WsdPlayer::WsdCallback* callback, u32 callbackArg);
void nw4r_snd_WsdPlayer_UpdateChannel(WsdPlayer* self);
void nw4r_snd_WsdPlayer_ChannelCallbackFunc(Channel* dropChannel, Channel::ChannelCallbackStatus status, u32 callbackArg);
}
inline void WsdPlayer::InitParam(int voices, const WsdCallback* callback, u32 callbackArg) { nw4r_snd_WsdPlayer_InitParam(this, voices, callback, callbackArg); }
inline bool WsdPlayer::Prepare(const void* wsdData, int index, StartOffsetType startType, int startOffset, int voices, const WsdCallback* callback, u32 callbackArg) { return nw4r_snd_WsdPlayer_Prepare(this, wsdData, index, startType, startOffset, voices, callback, callbackArg); }
inline void WsdPlayer::SetChannelPriority(int priority) { nw4r_snd_WsdPlayer_SetChannelPriority(this, priority); }
inline void WsdPlayer::SetReleasePriorityFix(bool flag) { nw4r_snd_WsdPlayer_SetReleasePriorityFix(this, flag); }
inline void WsdPlayer::Update() { nw4r_snd_WsdPlayer_Update(this); }
inline bool WsdPlayer::StartChannel(const WsdCallback* callback, u32 callbackArg) { return nw4r_snd_WsdPlayer_StartChannel(this, callback, callbackArg); }
inline void WsdPlayer::UpdateChannel() { nw4r_snd_WsdPlayer_UpdateChannel(this); }
inline void WsdPlayer::ChannelCallbackFunc(Channel* dropChannel, Channel::ChannelCallbackStatus status, u32 callbackArg) { nw4r_snd_WsdPlayer_ChannelCallbackFunc(dropChannel, status, callbackArg); }

/* ------------------------------------------------------------------ tasks, heaps, streams */
class TaskManager;
class Task {
public:
    Task() : mBusyFlag(false) {}
    virtual ~Task();           // 0x8
    virtual void Execute() = 0;  // 0xC
    virtual void Cancel() {}     // 0x10
    virtual void OnCancel() {}   // 0x14
    ut::LinkListNode mTaskNode; // 0x4
    bool mBusyFlag;             // 0xC
};
class TaskManager {
public:
    enum TaskPriority { PRIORITY_LOW, PRIORITY_MIDDLE, PRIORITY_HIGH, PRIORITY_MAX };
    static TaskManager& GetInstance();
    void AppendTask(Task* task, TaskPriority priority);
    void CancelTask(Task* task);
};
class SoundMemoryAllocatable {
public:
    virtual ~SoundMemoryAllocatable() {} // 0x8
    virtual void* Alloc(ulong size) = 0; // 0xC
};
class PlayerHeap : public SoundMemoryAllocatable {
public:
    PlayerHeap();
    virtual ~PlayerHeap();
    virtual void* Alloc(ulong size);
    bool Create(void* buffer, ulong size);
    BasicSound* mSound;     // 0x4
    SoundPlayer* mPlayer;   // 0x8
    void* firstByte_;    // 0xC
    void* lastByte_;      // 0x10
    void* blockAddress_;    // 0x14
    ut::LinkListNode mNode; // 0x18
};
} // namespace detail
} // namespace snd

namespace ut {
struct RuntimeTypeInfo {
    bool IsDerivedFrom(const RuntimeTypeInfo* info) const {
        for (const RuntimeTypeInfo* it = this; it != NULL; it = it->mParentTypeInfo) {
            if (it == info) {
                return true;
            }
        }
        return false;
    }
    const RuntimeTypeInfo* mParentTypeInfo; // 0x0
};
class FileStream {
public:
    virtual const RuntimeTypeInfo* GetRuntimeTypeInfo() const = 0; // 0x8
    virtual ~FileStream() {}                                       // 0xC
    virtual void Close() = 0;                                      // 0x10
    virtual s32 Read(void* dst, u32 size) = 0;                     // 0x14
    virtual bool at_0x18() = 0;                                    // 0x18
    virtual void at_0x1C() = 0;                                    // 0x1C
    virtual bool at_0x20() = 0;                                    // 0x20
    virtual bool at_0x24() const = 0;                              // 0x24
    virtual bool CanAsync() const = 0;                             // 0x28
    virtual bool at_0x2C() const = 0;                              // 0x2C
    virtual u32 at_0x30() const = 0;                               // 0x30
    virtual u32 at_0x34() const = 0;                               // 0x34
    virtual u32 at_0x38() const = 0;                               // 0x38
    virtual u32 at_0x3C() const = 0;                               // 0x3C
    virtual u32 GetSize() const = 0;                               // 0x40
    virtual void Seek(s32 offset, u32 origin) = 0;                 // 0x44
    virtual void Cancel() = 0;                                     // 0x48
    virtual bool CancelAsync(void* callback, void* arg) = 0;       // 0x4C
    virtual bool CanSeek() const = 0;                              // 0x50
    virtual bool CanCancel() const = 0;                            // 0x54
    virtual u32 Tell() const = 0;                                  // 0x58
};
class DvdFileStream : public FileStream {
public:
    void SetPriority(int priority) { mPriority = priority; }
    u8 unk4[0x64];
    int mPriority; // 0x68
};
extern "C" const RuntimeTypeInfo nw4r_ut_DvdFileStream_typeInfo;
/* DynamicCast<DvdFileStream*> */
inline DvdFileStream* DynamicCastDvdFileStream(FileStream* stream) {
    const RuntimeTypeInfo* derivedInfo = &nw4r_ut_DvdFileStream_typeInfo;
    if (stream != NULL && stream->GetRuntimeTypeInfo()->IsDerivedFrom(derivedInfo)) {
        return static_cast<DvdFileStream*>(stream);
    }
    return NULL;
}
} // namespace ut

namespace snd {
namespace detail {
/* Pool of the sound objects of one type together with their list in the order of priority. */
template <typename T> class SoundInstanceManager {
public:
    typedef BasicSoundPrioList PrioList;
    void Free(T* sound) {
        ut::MutexLock lock(mMutex);
        if (mPriorityList.IsEmpty()) {
            lock.Unlock();
            return;
        }
        RemovePriorityList(sound);
        sound->~T();
        mPool.FreeImpl(sound);
        lock.Unlock();
    }
    u32 Create(void* buffer, u32 size) {
        ut::MutexLock lock(mMutex);
        u32 count = mPool.CreateImpl(buffer, size, sizeof(T));
        lock.Unlock();
        return count;
    }
    void Destroy(void* buffer, u32 size) {
        ut::MutexLock lock(mMutex);
        mPool.DestroyImpl(buffer, size);
        lock.Unlock();
    }
    void UpdatePriority(T* sound, int priority) {
        ut::MutexLock lock(mMutex);
        RemovePriorityList(sound);
        InsertPriorityList(sound, priority);
        lock.Unlock();
    }
    T* GetLowestPrioritySound() { return mPriorityList.IsEmpty() ? NULL : static_cast<T*>(&mPriorityList.GetFront()); }
    void RemovePriorityList(T* sound) { mPriorityList.Erase(sound); }
    void InsertPriorityList(T* sound, int priority) {
        PrioList::Iterator it = mPriorityList.GetBeginIter();
        for (; it != mPriorityList.GetEndIter(); ++it) {
            if (priority < it->CalcCurrentPlayerPriority()) {
                break;
            }
        }
        mPriorityList.Insert(it, sound);
    }
    PoolImpl mPool;         // 0x0
    PrioList mPriorityList; // 0x4
    OSMutex mMutex;         // 0x10
};
/* puts a sound at its new place in the priority list of its manager */
template <typename T> inline void UpdateSoundPriority(T* sound) {
    int priority = sound->CalcCurrentPlayerPriority();
    SoundInstanceManager<T>* manager = sound->mManager;
    OSMutex* mutex = &manager->mMutex;
    OSLockMutex(mutex);
    manager->RemovePriorityList(sound);
    manager->InsertPriorityList(sound, priority);
    OSUnlockMutex(mutex);
}

/* ------------------------------------------------------------------ sequence sound */
class SeqSound;
} // namespace detail
class SeqSoundHandle {
public:
    void DetachSound();
    bool IsAttachedSound() const { return mSound != NULL; }
    detail::SeqSound* mSound; // 0x0
};
extern "C" {
void nw4r_snd_SeqSoundHandle_DetachSound(SeqSoundHandle* self);
}
inline void SeqSoundHandle::DetachSound() { nw4r_snd_SeqSoundHandle_DetachSound(this); }

namespace detail {
class SeqSound : public BasicSound {
public:
    typedef void (*LoadCallback)(bool result, const void* base, void* arg);
    static const int FILE_BUFFER_SIZE = 512;
    class SeqLoadTask : public Task {
    public:
        SeqLoadTask() : mFileStream(NULL), mBuffer(NULL), mCallback(NULL), mCallbackData(NULL) {}
        virtual ~SeqLoadTask() {}
        virtual void Execute();  // 0xC
        virtual void Cancel();   // 0x10
        virtual void OnCancel(); // 0x14
        ut::FileStream* mFileStream; // 0x10
        void* mBuffer;               // 0x14
        s32 mBufferSize;             // 0x18
        LoadCallback mCallback;      // 0x1C
        void* mCallbackData;         // 0x20
    };
    SeqSound(SoundInstanceManager<SeqSound>* manager, int priority, int ambientPriority);
    virtual const void* GetRuntimeTypeInfo() const;
    virtual ~SeqSound();
    virtual void Shutdown();
    virtual bool IsPrepared() const { return mPreparedFlag; }
    virtual bool IsAttachedTempSpecialHandle();
    virtual void DetachTempSpecialHandle();
    virtual void InitParam();
    virtual BasicPlayer& GetBasicPlayer() { return mSeqPlayer; }
    virtual const BasicPlayer& GetBasicPlayer() const { return mSeqPlayer; }
    virtual void OnUpdatePlayerPriority();
    SeqPlayer::SetupResult Setup(SeqTrackAllocator* allocator, u32 allocTrackFlags, NoteOnCallback* callback);
    void Prepare(const void* base, s32 seqOffset, SeqPlayer::OffsetType startType, int startOffset);
    static void NotifyLoadAsyncEndSeqData(bool result, const void* base, void* callbackArg);
    void Skip(SeqPlayer::OffsetType offsetType, int offset) {
        if (offset > 0) {
            mSeqPlayer.Skip(offsetType, offset);
        }
    }
    bool LoadData(LoadCallback callback, void* callbackArg) {
        mLoadingFlag = true;
        PlayerHeap* heap = GetPlayerHeap();
        if (heap == NULL) {
            return false;
        }
        u32 size = mFileStream->GetSize();
        void* buffer = heap->Alloc(size);
        if (buffer == NULL) {
            return false;
        }
        mSeqLoadTask.mFileStream = mFileStream;
        mSeqLoadTask.mBuffer = buffer;
        mSeqLoadTask.mBufferSize = size;
        mSeqLoadTask.mCallback = callback;
        mSeqLoadTask.mCallbackData = callbackArg;
        TaskManager::GetInstance().AppendTask(&mSeqLoadTask, TaskManager::PRIORITY_MIDDLE);
        return true;
    }

    SeqPlayer mSeqPlayer;                      // 0x100
    SeqSoundHandle* mTempSpecialHandle;        // 0x280
    SoundInstanceManager<SeqSound>* mManager;  // 0x284
    s32 mSeqOffset;                            // 0x288
    SeqPlayer::OffsetType mStartOffsetType;    // 0x28C
    int mStartOffset;                          // 0x290
    bool mLoadingFlag;                         // 0x294
    volatile bool mPreparedFlag;               // 0x295
    ut::FileStream* mFileStream;               // 0x298
    char mFileStreamBuffer[FILE_BUFFER_SIZE];  // 0x29C
    SeqLoadTask mSeqLoadTask;                  // 0x49C
};
extern "C" {
SeqPlayer::SetupResult nw4r_snd_SeqSound_Setup(SeqSound* self, SeqTrackAllocator* allocator, u32 allocTrackFlags, NoteOnCallback* callback);
void nw4r_snd_SeqSound_Prepare(SeqSound* self, const void* base, s32 seqOffset, SeqPlayer::OffsetType startType, int startOffset);
void nw4r_snd_SeqSound_NotifyLoadAsyncEndSeqData(bool result, const void* base, void* callbackArg);
}
inline SeqPlayer::SetupResult SeqSound::Setup(SeqTrackAllocator* allocator, u32 allocTrackFlags, NoteOnCallback* callback) { return nw4r_snd_SeqSound_Setup(this, allocator, allocTrackFlags, callback); }
inline void SeqSound::Prepare(const void* base, s32 seqOffset, SeqPlayer::OffsetType startType, int startOffset) { nw4r_snd_SeqSound_Prepare(this, base, seqOffset, startType, startOffset); }
inline void SeqSound::NotifyLoadAsyncEndSeqData(bool result, const void* base, void* callbackArg) { nw4r_snd_SeqSound_NotifyLoadAsyncEndSeqData(result, base, callbackArg); }
extern "C" void nw4r_snd_SeqSound_Prepare_fileStream(SeqSound* self, ut::FileStream* fileStream, s32 seqOffset, SeqPlayer::OffsetType startType, int startOffset);

/* ------------------------------------------------------------------ wave sound */
class WaveSound;
} // namespace detail
class WaveSoundHandle {
public:
    void DetachSound();
    bool IsAttachedSound() const { return mSound != NULL; }
    detail::WaveSound* mSound; // 0x0
};
extern "C" {
void nw4r_snd_WaveSoundHandle_DetachSound(WaveSoundHandle* self);
}
inline void WaveSoundHandle::DetachSound() { nw4r_snd_WaveSoundHandle_DetachSound(this); }

namespace detail {
class WaveSound : public BasicSound {
public:
    WaveSound(SoundInstanceManager<WaveSound>* manager, int priority, int ambientPriority);
    virtual const void* GetRuntimeTypeInfo() const;
    virtual ~WaveSound() {}
    virtual void Shutdown();
    virtual bool IsPrepared() const { return mPreparedFlag; }
    virtual bool IsAttachedTempSpecialHandle();
    virtual void DetachTempSpecialHandle();
    virtual BasicPlayer& GetBasicPlayer() { return mWsdPlayer; }
    virtual const BasicPlayer& GetBasicPlayer() const { return mWsdPlayer; }
    virtual void OnUpdatePlayerPriority();
    bool Prepare(const void* wsdData, int index, WsdPlayer::StartOffsetType startType, int startOffset, const WsdPlayer::WsdCallback* callback, u32 callbackArg);

    WsdPlayer mWsdPlayer;                      // 0x100
    WaveSoundHandle* mTempSpecialHandle;       // 0x234
    SoundInstanceManager<WaveSound>* mManager; // 0x238
    bool mPreparedFlag;                        // 0x23C
};
extern "C" {
bool nw4r_snd_WaveSound_Prepare(WaveSound* self, const void* wsdData, int index, WsdPlayer::StartOffsetType startType, int startOffset, const WsdPlayer::WsdCallback* callback, u32 callbackArg);
}
inline bool WaveSound::Prepare(const void* wsdData, int index, WsdPlayer::StartOffsetType startType, int startOffset, const WsdPlayer::WsdCallback* callback, u32 callbackArg) { return nw4r_snd_WaveSound_Prepare(this, wsdData, index, startType, startOffset, callback, callbackArg); }
} // namespace detail

/* ------------------------------------------------------------------ stream player */
extern "C" {
s32 DVDGetDriveStatus(void);
void DCInvalidateRange(void* addr, u32 size);
void DCFlushRange(void* addr, u32 size);
}
namespace detail {
class StrmBufferPool {
public:
    void Setup(void* buffer, ulong size, int blockCount);
    void Shutdown();
    void* Alloc();
    void Free(void* buffer);
    u32 GetBlockSize() const { return mBlockSize; }
    void* mBuffer;    // 0x0
    u32 mBufferSize;  // 0x4
    u32 mBlockSize;   // 0x8
    int mBlockCount;  // 0xC
    int mAllocCount;  // 0x10
    u8 mAllocFlags[4]; // 0x14
};

class StrmFileReader {
public:
    enum { TRACK_CHANNEL_MAX = 32 };
    struct StrmInfo {
        int format;              // 0x0
        bool loopFlag;           // 0x4
        int numChannels;         // 0x8
        int sampleRate;          // 0xC
        u16 blockHeaderOffset;   // 0x10
        u32 loopStart;           // 0x14
        u32 loopEnd;             // 0x18
        u32 dataOffset;          // 0x1C
        u32 numBlocks;           // 0x20
        u32 blockSize;           // 0x24
        u32 blockSamples;        // 0x28
        u32 lastBlockSize;       // 0x2C
        u32 lastBlockSamples;    // 0x30
        u32 lastBlockPaddedSize; // 0x34
        u32 adpcmDataInterval;   // 0x38
        u32 adpcmDataSize;       // 0x3C
    };
    struct StrmTrackInfo {
        u8 volume;                          // 0x0
        u8 pan;                             // 0x1
        int channelCount;                   // 0x4
        u8 channelIndex[TRACK_CHANNEL_MAX]; // 0x8
    };
    StrmFileReader();
    const void* mHeader;    // 0x0
    const void* mHeadBlock; // 0x4
};
extern "C" void nw4r_snd_StrmFileReader_ctor(StrmFileReader* self);
inline StrmFileReader::StrmFileReader() { nw4r_snd_StrmFileReader_ctor(this); }

class StrmFileLoader {
public:
    StrmFileLoader(ut::FileStream& stream) : mStream(stream) {}
    bool LoadFileHeader(void* buffer, ulong size);
    bool ReadStrmInfo(StrmFileReader::StrmInfo* info) const;
    bool ReadStrmTrackInfo(StrmFileReader::StrmTrackInfo* info, int track) const;
    bool ReadAdpcmInfo(AdpcmParam* param, AdpcmLoopParam* loopParam, int channel) const;
    bool ReadAdpcBlockData(u16* yn1, u16* yn2, int block, int channels);
    int GetChannelCount() const;
    ut::FileStream& mStream; // 0x0
    StrmFileReader mReader;  // 0x4
};

class StrmPlayer : public BasicPlayer, public SoundThread::PlayerCallback {
public:
    enum { STRM_CHANNEL_MAX = 16, STRM_TRACK_MAX = 8, DATA_BLOCK_COUNT_MIN = 4, DATA_BLOCK_COUNT_MAX = 32, DATA_BLOCK_SIZE_MAX = 0x2000, LOAD_BUFFER_SIZE = 0x4000 };
    enum { FORMAT_ADPCM = 3 };
    enum SetupResult { SETUP_SUCCESS, START_NO_BUFFER, SETUP_ERR_NO_TRACK };
    enum StartOffsetType { START_OFFSET_TYPE_SAMPLE, START_OFFSET_TYPE_MILLISEC };
    struct StrmHeaderLoadTask : public Task {
        virtual ~StrmHeaderLoadTask() {}
        virtual void Execute();
        virtual void Cancel();
        virtual void OnCancel();
        StrmPlayer* strmPlayer;          // 0x10
        ut::FileStream* fileStream;      // 0x14
        StartOffsetType startOffsetType; // 0x18
        int startOffset;                 // 0x1C
    };
    struct StrmDataLoadTask : public Task {
        StrmDataLoadTask() : strmPlayer(NULL), fileStream(NULL), size(0), offset(0), blockSize(0), bufferBlockIndex(-1), needUpdateAdpcmLoop(false) {}
        virtual ~StrmDataLoadTask() {}
        virtual void Execute();
        virtual void Cancel();
        virtual void OnCancel();
        StrmPlayer* strmPlayer;     // 0x10
        ut::FileStream* fileStream; // 0x14
        u32 size;                   // 0x18
        s32 offset;                 // 0x1C
        u32 blockSize;              // 0x20
        int bufferBlockIndex;       // 0x24
        bool needUpdateAdpcmLoop;   // 0x28
        ut::LinkListNode link;      // 0x2C
    };
    typedef ut::LinkList<StrmDataLoadTask, 0x2C> StrmDataLoadTaskList;
    struct StrmTrack {
        bool activeFlag;                     // 0x0
        Voice* voice;                        // 0x4
        StrmFileReader::StrmTrackInfo info;  // 0x8
        f32 volume;                          // 0x30
        f32 pan;                             // 0x34
    };
    struct StrmChannel {
        void* bufferAddress;      // 0x0
        AdpcmParam adpcmParam;    // 0x4
        AdpcmLoopParam loopParam; // 0x2C
        u16 adpcmPredScale;       // 0x32 predictor and scale of the first block of the buffer
    };

    StrmPlayer();
    virtual ~StrmPlayer();
    virtual bool Start();
    virtual void Stop();
    virtual void Pause(bool flag);
    virtual bool IsActive() const { return mActiveFlag; }
    virtual bool IsStarted() const { return mStartedFlag; }
    virtual bool IsPause() const { return mPauseFlag; }
    virtual void OnUpdateFrameSoundThread();
    virtual void OnUpdateVoiceSoundThread();
    virtual void OnShutdownSoundThread() { Stop(); }
    SetupResult Setup(StrmBufferPool* bufferPool, int channels, u32 trackFlags, int voices);
    void Shutdown();
    bool Prepare(ut::FileStream* fileStream, StartOffsetType startType, int startOffset);
    void InitParam();
    bool LoadHeader(ut::FileStream* fileStream, StartOffsetType startType, int startOffset);
    bool LoadStreamData(ut::FileStream* fileStream, int offset, u32 size, u32 blockSize, int blockIndex, bool needUpdateAdpcmLoop);
    bool SetupPlayer();
    bool AllocVoices(int voices);
    void Update();
    void UpdateVoiceParam(StrmTrack* track);
    void UpdateBuffer();
    void UpdateLoopAddress(u32 startSample, u32 endSample);
    void UpdatePlayingBlockIndex();
    void UpdateDataLoopAddress(int endBlock);
    void SetLoopEndToZeroBuffer(int endBlock);
    void UpdateLoadingBlockIndex();
    void UpdatePauseStatus();
    bool CalcStartOffset(int* blockIndex, u32* blockOffset, int* loopCount);
    void SetTrackVolume(u32 trackFlags, f32 volume);
    StrmTrack*GetPlayerTrack(int trackNo);
    static void VoiceCallbackFunc(Voice* dropVoice, Voice::VoiceCallbackStatus status, void* arg);
    bool IsPrepared() const { return mPreparedFlag; }
    void SetTaskErrorFlag() { mTaskErrorFlag = true; }
    void SetTaskCancelFlag() { mTaskCancelFlag = true; }
    StrmChannel* ChannelOfTrack(const StrmTrack& track, int index) {
        if (index >= CHANNEL_MAX) {
            return NULL;
        }
        int channel = track.info.channelIndex[index];
        if (channel >= STRM_CHANNEL_MAX) {
            return NULL;
        }
        return &mChannels[channel];
    }
    static bool IsDiskError(ut::FileStream* fileStream) {
        ut::DvdFileStream* stream = ut::DynamicCastDvdFileStream(fileStream);
        if (stream == NULL) {
            return false;
        }
        return static_cast<u32>(DVDGetDriveStatus()) > 1;
    }
    int CalcLoadingBufferBlockCount() const {
        int restBlocks = (mLastBlockIndex - mLoadingDataBlockIndex) + 1;
        int loopBlocks = (mLastBlockIndex - mLoopStartBlockIndex) + 1;
        if ((mBufferBlockCountBase + 1 - restBlocks) % loopBlocks == 0) {
            return mBufferBlockCountBase + 1;
        }
        return mBufferBlockCountBase;
    }
    bool TakeStreamBuffers() {
        for (int i = 0; i < mChannelCount; i++) {
            void* buffer = mBufferPool->Alloc();
            if (buffer == NULL) {
                for (int j = 0; j < i; j++) {
                    mBufferPool->Free(mChannels[j].bufferAddress);
                    mChannels[j].bufferAddress = NULL;
                }
                return false;
            }
            mChannels[i].bufferAddress = buffer;
        }
        return true;
    }
    void GiveBackStreamBuffers() {
        for (int i = 0; i < mChannelCount; i++) {
            if (mChannels[i].bufferAddress != NULL) {
                mBufferPool->Free(mChannels[i].bufferAddress);
                mChannels[i].bufferAddress = NULL;
            }
        }
    }
    void GiveBackVoices() {
        ut::InterruptState lock = ut::LockInterrupts();
        for (int i = 0; i < mTrackCount; i++) {
            StrmTrack& track = mTracks[i];
            if (track.activeFlag && track.voice != NULL) {
                track.voice->Free();
                track.voice = NULL;
            }
        }
        lock.Unlock();
    }
    /* body of Shutdown */
    void ShutdownInline() {
        Stop();
        SoundThreadLock lock;
        if (!mSetupFlag) {
            lock.Unlock();
            return;
        }
        mBufferPool = NULL;
        mStrmDataLoadTaskPool.DestroyImpl(mStrmDataLoadTaskArea, sizeof(mStrmDataLoadTaskArea));
        mSetupFlag = false;
        lock.Unlock();
    }

    StrmFileReader::StrmInfo mStrmInfo; // 0xDC
    bool mSetupFlag;                    // 0x11C
    bool mActiveFlag;                   // 0x11D
    bool mStartedFlag;                  // 0x11E
    bool mPreparedFlag;                 // 0x11F
    bool mTaskErrorFlag;                // 0x120
    bool mTaskCancelFlag;               // 0x121
    bool mLoadingDelayFlag;             // 0x122
    bool mPauseFlag;                    // 0x123
    bool mPauseStatus;                  // 0x124
    bool mLoadWaitFlag;                 // 0x125
    bool mNoRealtimeLoadFlag;           // 0x126
    bool mSkipUpdateAdpcmLoop;          // 0x127
    bool mValidAdpcmLoop;               // 0x128
    bool mPlayFinishFlag;               // 0x129
    bool mLoadFinishFlag;               // 0x12A
    bool hasStreamBuffers_;          // 0x12B
    int mLoopCounter;                   // 0x12C
    int mPrepareCounter;                // 0x130
    int mChangeNumBlocks;               // 0x134
    int mDataBlockSize;                 // 0x138
    int mBufferBlockCount;              // 0x13C
    int mBufferBlockCountBase;          // 0x140
    int mLoadingBufferBlockCount;       // 0x144
    int mLoadingBufferBlockIndex;       // 0x148
    int mLoadingDataBlockIndex;         // 0x14C
    int mPlayingBufferBlockCount;       // 0x150
    int mPlayingBufferBlockIndex;       // 0x154
    int mPlayingDataBlockIndex;         // 0x158
    int mLoopStartBlockIndex;           // 0x15C
    int mLastBlockIndex;                // 0x160
    int mLoadTaskCount;                 // 0x164
    StartOffsetType mStartOffsetType;   // 0x168
    int mStartOffset;                   // 0x16C
    StrmHeaderLoadTask mStrmHeaderLoadTask;                       // 0x170
    StrmDataLoadTaskList mStrmDataLoadTaskList;                   // 0x190
    InstancePool<StrmDataLoadTask> mStrmDataLoadTaskPool;         // 0x19C
    StrmDataLoadTask mStrmDataLoadTaskArea[DATA_BLOCK_COUNT_MAX]; // 0x1A0
    StrmBufferPool* mBufferPool;                                  // 0x820
    ut::FileStream* mFileStream;                                  // 0x824
    int mTrackCount;                                              // 0x828
    int mChannelCount;                                            // 0x82C
    int mVoiceOutCount;                                           // 0x830
    StrmChannel mChannels[STRM_CHANNEL_MAX];                      // 0x834
    StrmTrack mTracks[STRM_TRACK_MAX];                            // 0xB74
};
extern "C" {
StrmPlayer::SetupResult nw4r_snd_StrmPlayer_Setup(StrmPlayer* self, StrmBufferPool* bufferPool, int channels, u32 trackFlags, int voices);
void nw4r_snd_StrmPlayer_Shutdown(StrmPlayer* self);
bool nw4r_snd_StrmPlayer_Prepare(StrmPlayer* self, ut::FileStream* fileStream, StrmPlayer::StartOffsetType startType, int startOffset);
void nw4r_snd_StrmPlayer_InitParam(StrmPlayer* self);
bool nw4r_snd_StrmPlayer_LoadHeader(StrmPlayer* self, ut::FileStream* fileStream, StrmPlayer::StartOffsetType startType, int startOffset);
bool nw4r_snd_StrmPlayer_LoadStreamData(StrmPlayer* self, ut::FileStream* fileStream, int offset, u32 size, u32 blockSize, int blockIndex, bool needUpdateAdpcmLoop);
bool nw4r_snd_StrmPlayer_SetupPlayer(StrmPlayer* self);
bool nw4r_snd_StrmPlayer_AllocVoices(StrmPlayer* self, int voices);
void nw4r_snd_StrmPlayer_Update(StrmPlayer* self);
void nw4r_snd_StrmPlayer_UpdateVoiceParam(StrmPlayer* self, StrmPlayer::StrmTrack* track);
void nw4r_snd_StrmPlayer_UpdateBuffer(StrmPlayer* self);
void nw4r_snd_StrmPlayer_UpdateLoopAddress(StrmPlayer* self, u32 startSample, u32 endSample);
void nw4r_snd_StrmPlayer_UpdatePlayingBlockIndex(StrmPlayer* self);
void nw4r_snd_StrmPlayer_UpdateDataLoopAddress(StrmPlayer* self, int endBlock);
void nw4r_snd_StrmPlayer_SetLoopEndToZeroBuffer(StrmPlayer* self, int endBlock);
void nw4r_snd_StrmPlayer_UpdateLoadingBlockIndex(StrmPlayer* self);
void nw4r_snd_StrmPlayer_UpdatePauseStatus(StrmPlayer* self);
bool nw4r_snd_StrmPlayer_CalcStartOffset(StrmPlayer* self, int* blockIndex, u32* blockOffset, int* loopCount);
void nw4r_snd_StrmPlayer_SetTrackVolume(StrmPlayer* self, u32 trackFlags, f32 volume);
StrmPlayer::StrmTrack* nw4r_snd_StrmPlayer_GetPlayerTrack(StrmPlayer* self, int trackNo);
}
inline StrmPlayer::SetupResult StrmPlayer::Setup(StrmBufferPool* bufferPool, int channels, u32 trackFlags, int voices) { return nw4r_snd_StrmPlayer_Setup(this, bufferPool, channels, trackFlags, voices); }
inline void StrmPlayer::Shutdown() { nw4r_snd_StrmPlayer_Shutdown(this); }
inline bool StrmPlayer::Prepare(ut::FileStream* fileStream, StartOffsetType startType, int startOffset) { return nw4r_snd_StrmPlayer_Prepare(this, fileStream, startType, startOffset); }
inline void StrmPlayer::InitParam() { nw4r_snd_StrmPlayer_InitParam(this); }
inline bool StrmPlayer::LoadHeader(ut::FileStream* fileStream, StartOffsetType startType, int startOffset) { return nw4r_snd_StrmPlayer_LoadHeader(this, fileStream, startType, startOffset); }
inline bool StrmPlayer::LoadStreamData(ut::FileStream* fileStream, int offset, u32 size, u32 blockSize, int blockIndex, bool needUpdateAdpcmLoop) { return nw4r_snd_StrmPlayer_LoadStreamData(this, fileStream, offset, size, blockSize, blockIndex, needUpdateAdpcmLoop); }
inline bool StrmPlayer::SetupPlayer() { return nw4r_snd_StrmPlayer_SetupPlayer(this); }
inline bool StrmPlayer::AllocVoices(int voices) { return nw4r_snd_StrmPlayer_AllocVoices(this, voices); }
inline void StrmPlayer::Update() { nw4r_snd_StrmPlayer_Update(this); }
inline void StrmPlayer::UpdateVoiceParam(StrmTrack* track) { nw4r_snd_StrmPlayer_UpdateVoiceParam(this, track); }
inline void StrmPlayer::UpdateBuffer() { nw4r_snd_StrmPlayer_UpdateBuffer(this); }
inline void StrmPlayer::UpdateLoopAddress(u32 startSample, u32 endSample) { nw4r_snd_StrmPlayer_UpdateLoopAddress(this, startSample, endSample); }
inline void StrmPlayer::UpdatePlayingBlockIndex() { nw4r_snd_StrmPlayer_UpdatePlayingBlockIndex(this); }
inline void StrmPlayer::UpdateDataLoopAddress(int endBlock) { nw4r_snd_StrmPlayer_UpdateDataLoopAddress(this, endBlock); }
inline void StrmPlayer::SetLoopEndToZeroBuffer(int endBlock) { nw4r_snd_StrmPlayer_SetLoopEndToZeroBuffer(this, endBlock); }
inline void StrmPlayer::UpdateLoadingBlockIndex() { nw4r_snd_StrmPlayer_UpdateLoadingBlockIndex(this); }
inline void StrmPlayer::UpdatePauseStatus() { nw4r_snd_StrmPlayer_UpdatePauseStatus(this); }
inline bool StrmPlayer::CalcStartOffset(int* blockIndex, u32* blockOffset, int* loopCount) { return nw4r_snd_StrmPlayer_CalcStartOffset(this, blockIndex, blockOffset, loopCount); }
inline void StrmPlayer::SetTrackVolume(u32 trackFlags, f32 volume) { nw4r_snd_StrmPlayer_SetTrackVolume(this, trackFlags, volume); }
inline StrmPlayer::StrmTrack* StrmPlayer::GetPlayerTrack(int trackNo) { return nw4r_snd_StrmPlayer_GetPlayerTrack(this, trackNo); }
extern "C" {
extern u8 lbl_8038F640[StrmPlayer::LOAD_BUFFER_SIZE]; /* sLoadBuffer */
extern OSMutex lbl_80393640;                          /* sLoadBufferMutex */
}
} // namespace detail

/* ------------------------------------------------------------------ stream sound */
namespace detail { class StrmSound; }
class StrmSoundHandle {
public:
    void DetachSound();
    bool IsAttachedSound() const { return mSound != NULL; }
    detail::StrmSound* mSound; // 0x0
};
extern "C" {
void nw4r_snd_StrmSoundHandle_DetachSound(StrmSoundHandle* self);
}
inline void StrmSoundHandle::DetachSound() { nw4r_snd_StrmSoundHandle_DetachSound(this); }

namespace detail {
class StrmSound : public BasicSound {
public:
    StrmSound(SoundInstanceManager<StrmSound>* manager, int priority, int ambientPriority);
    virtual const void* GetRuntimeTypeInfo() const;
    virtual ~StrmSound() {}
    virtual void Shutdown();
    virtual bool IsPrepared() const { return mStrmPlayer.IsPrepared(); }
    virtual bool IsAttachedTempSpecialHandle();
    virtual void DetachTempSpecialHandle();
    virtual void InitParam();
    virtual BasicPlayer& GetBasicPlayer() { return mStrmPlayer; }
    virtual const BasicPlayer& GetBasicPlayer() const { return mStrmPlayer; }
    virtual void OnUpdatePlayerPriority();
    StrmPlayer::SetupResult Setup(StrmBufferPool* bufferPool, int channels, u32 trackFlags);
    void UpdateParam();

    StrmPlayer mStrmPlayer;                    // 0x100
    StrmSoundHandle* mTempSpecialHandle;       // 0xE34
    SoundInstanceManager<StrmSound>* mManager; // 0xE38
    MoveValue<f32, int> trackLoudness_[8];       // 0xE3C
    ut::FileStream* mFileStream;               // 0xEBC
    char mFileStreamBuffer[512];               // 0xEC0
};
extern "C" {
StrmPlayer::SetupResult nw4r_snd_StrmSound_Setup(StrmSound* self, StrmBufferPool* bufferPool, int channels, u32 trackFlags);
void nw4r_snd_StrmSound_UpdateParam(StrmSound* self);
}
inline StrmPlayer::SetupResult StrmSound::Setup(StrmBufferPool* bufferPool, int channels, u32 trackFlags) { return nw4r_snd_StrmSound_Setup(this, bufferPool, channels, trackFlags); }
inline void StrmSound::UpdateParam() { nw4r_snd_StrmSound_UpdateParam(this); }
} // namespace detail

/* ------------------------------------------------------------------ sound archive */
class SoundArchive;
namespace detail { class SoundArchiveFileReader; }
enum SoundType { SOUND_TYPE_INVALID, SOUND_TYPE_SEQ, SOUND_TYPE_STRM, SOUND_TYPE_WAVE };

class SoundArchive {
public:
    struct SoundInfo {
        u32 fileId;         // 0x0
        u32 playerId;       // 0x4
        int actorPlayerIndex;  // 0x8
        int playerPriority; // 0xC
        int volume;         // 0x10
        int remoteFilter;   // 0x14
        PanMode panMode;    // 0x18
        PanCurve panCurve;  // 0x1C
    };
    struct SeqSoundInfo {
        u32 dataOffset;              // 0x0
        u32 bankId;                  // 0x4
        u32 allocTrack;              // 0x8
        int channelPriority;         // 0xC
        bool releasePriorityFixFlag; // 0x10
    };
    struct StrmSoundInfo {
        u32 startPosition;     // 0x0
        u16 channelsToUse; // 0x4
        u16 tracksToUse;    // 0x6
    };
    struct WaveSoundInfo {
        int subNo;                   // 0x0
        int channelPriority;         // 0x4
        bool releasePriorityFixFlag; // 0x8
    };
    struct Sound3DParam {
        u32 flags;          // 0x0
        u8 decayCurve;      // 0x4
        u8 decayRatio;      // 0x5
        u8 dopplerAmount;   // 0x6
    };
    struct BankInfo { u32 fileId; };
    struct PlayerInfo {
        int playableSoundCount; // 0x0
        u32 heapSize;           // 0x4
    };
    struct GroupInfo;
    struct GroupItemInfo {
        u32 fileId;         // 0x0
        u32 offset;         // 0x4
        u32 size;           // 0x8
        u32 waveDataOffset; // 0xC
        u32 waveDataSize;   // 0x10
    };
    struct FileInfo {
        u32 fileSize;            // 0x0
        u32 waveDataFileSize;    // 0x4
        const char* extFilePath; // 0x8
        u32 filePosCount;        // 0xC
    };
    struct FilePos {
        u32 groupId; // 0x0
        u32 index;   // 0x4
    };
    struct SoundArchivePlayerInfo {
        int seqSoundCount;    // 0x0
        int seqTrackCount;    // 0x4
        int strmSoundCount;   // 0x8
        int strmTrackCount;   // 0xC
        int strmChannelCount; // 0x10
        int waveSoundCount;   // 0x14
        int waveTrackCount;   // 0x18
    };
    SoundArchive();
    virtual ~SoundArchive();                                                                                                           // 0x8
    virtual const void* detail_GetFileAddress(u32 id) const = 0;                                                                       // 0xC
    virtual const void* detail_GetWaveDataFileAddress(u32 id) const = 0;                                                               // 0x10
    virtual int detail_GetRequiredStreamBufferSize() const = 0;                                                                        // 0x14
    virtual ut::FileStream* OpenStream(void* buffer, int bufferSize, u32 offset, u32 length) const = 0;                                // 0x18
    virtual ut::FileStream* OpenExtStream(void* buffer, int bufferSize, const char* extPath, u32 offset, u32 length) const = 0; // 0x1C
    bool IsAvailable() const;
    u32 GetPlayerCount() const;
    ulong GetGroupCount() const;
    u32 GetSoundUserParam(u32 id) const;
    SoundType GetSoundType(u32 id) const;
    bool ReadSoundInfo(u32 id, SoundInfo* info) const;
    bool detail_ReadSeqSoundInfo(u32 id, SeqSoundInfo* info) const;
    bool detail_ReadStrmSoundInfo(u32 id, StrmSoundInfo* info) const;
    bool detail_ReadWaveSoundInfo(u32 id, WaveSoundInfo* info) const;
    bool ReadPlayerInfo(u32 id, PlayerInfo* info) const;
    bool ReadSoundArchivePlayerInfo(SoundArchivePlayerInfo* info) const;
    bool detail_ReadSound3DParam(u32 id, Sound3DParam* param) const;
    bool detail_ReadBankInfo(u32 id, BankInfo* info) const;
    bool detail_ReadGroupInfo(ulong id, GroupInfo* info) const;
    bool detail_ReadGroupItemInfo(ulong groupId, ulong itemId, GroupItemInfo* info) const;
    bool detail_ReadFileInfo(u32 id, FileInfo* info) const;
    bool detail_ReadFilePos(u32 fileId, u32 posId, FilePos* pos) const;
    ut::FileStream* detail_OpenFileStream(ulong id, void* buffer, int bufferSize) const;

    detail::SoundArchiveFileReader* mFileReader; // 0x4
    char mExtFileRoot[256];                      // 0x8
};
extern "C" {
u32 nw4r_snd_SoundArchive_GetPlayerCount(const SoundArchive* self);
u32 nw4r_snd_SoundArchive_GetSoundUserParam(const SoundArchive* self, u32 id);
SoundType nw4r_snd_SoundArchive_GetSoundType(const SoundArchive* self, u32 id);
bool nw4r_snd_SoundArchive_ReadSoundInfo(const SoundArchive* self, u32 id, SoundArchive::SoundInfo* info);
bool detail_ReadSeqSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive12SeqSoundInfo(const SoundArchive* self, u32 id, SoundArchive::SeqSoundInfo* info);
bool detail_ReadStrmSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive13StrmSoundInfo(const SoundArchive* self, u32 id, SoundArchive::StrmSoundInfo* info);
bool detail_ReadWaveSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive13WaveSoundInfo(const SoundArchive* self, u32 id, SoundArchive::WaveSoundInfo* info);
bool ReadPlayerInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive10PlayerInfo(const SoundArchive* self, u32 id, SoundArchive::PlayerInfo* info);
bool detail_ReadSound3DParam__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive12Sound3DParam(const SoundArchive* self, u32 id, SoundArchive::Sound3DParam* param);
bool detail_ReadBankInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive8BankInfo(const SoundArchive* self, u32 id, SoundArchive::BankInfo* info);
bool detail_ReadFilePos__Q34nw4r3snd12SoundArchiveCFUlUlPQ44nw4r3snd12SoundArchive7FilePos_80206DD8(const SoundArchive* self, u32 id, SoundArchive::FileInfo* info);
bool detail_ReadFilePos__Q34nw4r3snd12SoundArchiveCFUlUlPQ44nw4r3snd12SoundArchive7FilePos_80206DE0(const SoundArchive* self, u32 fileId, u32 posId, SoundArchive::FilePos* pos);
}
inline u32 SoundArchive::GetPlayerCount() const { return nw4r_snd_SoundArchive_GetPlayerCount(this); }
inline u32 SoundArchive::GetSoundUserParam(u32 id) const { return nw4r_snd_SoundArchive_GetSoundUserParam(this, id); }
inline SoundType SoundArchive::GetSoundType(u32 id) const { return nw4r_snd_SoundArchive_GetSoundType(this, id); }
inline bool SoundArchive::ReadSoundInfo(u32 id, SoundInfo* info) const { return nw4r_snd_SoundArchive_ReadSoundInfo(this, id, info); }
inline bool SoundArchive::detail_ReadSeqSoundInfo(u32 id, SeqSoundInfo* info) const { return detail_ReadSeqSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive12SeqSoundInfo(this, id, info); }
inline bool SoundArchive::detail_ReadStrmSoundInfo(u32 id, StrmSoundInfo* info) const { return detail_ReadStrmSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive13StrmSoundInfo(this, id, info); }
inline bool SoundArchive::detail_ReadWaveSoundInfo(u32 id, WaveSoundInfo* info) const { return detail_ReadWaveSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive13WaveSoundInfo(this, id, info); }
inline bool SoundArchive::ReadPlayerInfo(u32 id, PlayerInfo* info) const { return ReadPlayerInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive10PlayerInfo(this, id, info); }
inline bool SoundArchive::detail_ReadSound3DParam(u32 id, Sound3DParam* param) const { return detail_ReadSound3DParam__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive12Sound3DParam(this, id, param); }
inline bool SoundArchive::detail_ReadBankInfo(u32 id, BankInfo* info) const { return detail_ReadBankInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive8BankInfo(this, id, info); }
inline bool SoundArchive::detail_ReadFileInfo(u32 id, FileInfo* info) const { return detail_ReadFilePos__Q34nw4r3snd12SoundArchiveCFUlUlPQ44nw4r3snd12SoundArchive7FilePos_80206DD8(this, id, info); }
inline bool SoundArchive::detail_ReadFilePos(u32 fileId, u32 posId, FilePos* pos) const { return detail_ReadFilePos__Q34nw4r3snd12SoundArchiveCFUlUlPQ44nw4r3snd12SoundArchive7FilePos_80206DE0(this, fileId, posId, pos); }

/* ------------------------------------------------------------------ sound archive file */
namespace detail {
namespace SoundArchiveFile {
struct SeqSoundInfo {
    u32 dataOffset;        // 0x0
    u32 bankId;            // 0x4
    u32 allocTrack;        // 0x8
    u8 channelPriority;    // 0xC
    u8 releasePriorityFix; // 0xD
};
struct StrmSoundInfo {
    u32 startPosition;     // 0x0
    u16 channelsToUse; // 0x4: before version 1.4 a bit mask
    u16 tracksToUse;    // 0x6
};
struct WaveSoundInfo {
    s32 subNo;             // 0x0
    u32 allocTrack;        // 0x4
    u8 channelPriority;    // 0x8
    u8 releasePriorityFix; // 0x9
};
typedef Util::DataRef<void, SeqSoundInfo, StrmSoundInfo, WaveSoundInfo> SoundInfoOffset;
struct BankInfo {
    u32 stringId; // 0x0
    u32 fileId;   // 0x4
};
typedef Util::DataRef<BankInfo, void, void, void> BankRef;
typedef Util::Table<BankRef> BankTable;
struct Info {
    Util::DataRef<void, void, void, void> soundTableRef;     // 0x0
    Util::DataRef<BankTable, void, void, void> bankTableRef; // 0x8
};
} // namespace SoundArchiveFile

#define NW4R_FILE_VERSION(MAJOR, MINOR) ((MAJOR) << 8 | (MINOR))
class SoundArchiveFileReader {
public:
    SoundType GetSoundType(ulong id) const;
    bool ReadSoundInfo(ulong id, SoundArchive::SoundInfo* info) const;
    bool ReadSound3DParam(ulong id, SoundArchive::Sound3DParam* param) const;
    bool ReadSeqSoundInfo(ulong id, SoundArchive::SeqSoundInfo* info) const;
    bool ReadStrmSoundInfo(ulong id, SoundArchive::StrmSoundInfo* info) const;
    bool ReadWaveSoundInfo(ulong id, SoundArchive::WaveSoundInfo* info) const;
    bool ReadBankInfo(ulong id, SoundArchive::BankInfo* info) const;
    ulong GetPlayerCount() const;
    ulong GetSoundUserParam(ulong id) const;
    bool ReadFileInfo(ulong id, SoundArchive::FileInfo* info) const;
    bool ReadFilePos(ulong fileId, ulong id, SoundArchive::FilePos* pos) const;
    u16 GetVersion() const { return mVersion; }
    bool impl_GetSoundInfoOffset(ulong id, SoundArchiveFile::SoundInfoOffset* ref) const;
    const SoundArchiveFile::WaveSoundInfo* impl_GetWaveSoundInfo(u32 id) const {
        if (GetSoundType(id) != SOUND_TYPE_WAVE) {
            return NULL;
        }
        SoundArchiveFile::SoundInfoOffset ref;
        if (!impl_GetSoundInfoOffset(id, &ref)) {
            return NULL;
        }
        return Util::GetDataRefAddress3(ref, mInfo);
    }
    const SoundArchiveFile::BankInfo* impl_GetBankInfo(u32 id) const {
        const SoundArchiveFile::BankTable* table = Util::GetDataRefAddress0(mInfo->bankTableRef, mInfo);
        if (table == NULL) {
            return NULL;
        }
        if (id >= table->count) {
            return NULL;
        }
        return Util::GetDataRefAddress0(table->items[id], mInfo);
    }

    u32 mSignature;                      // 0x0: header of the file
    u16 mByteOrder;                      // 0x4
    u16 mVersion;                        // 0x6
    u8 unk8[0x20];                       // 0x8
    const SoundArchiveFile::Info* mInfo; // 0x28
    const void* mStringBase;             // 0x2C
};
} // namespace detail

/* ------------------------------------------------------------------ constructors and destructors
 * The symbols of many constructors and destructors are C names (nw4r_snd_X_ctor), so they are written as functions
 * that store the virtual table themselves. */
inline void SetVtable(void* object, const void* vtable) { *static_cast<const void**>(object) = vtable; }

/* ------------------------------------------------------------------ effects */
struct FxReverbHiParam {
    f32 preDelayTime; // 0x0
    f32 fusedTime;    // 0x4
    f32 coloration;   // 0x8
    f32 damping;      // 0xC
    f32 crossTalk;    // 0x10
    f32 earlyGain;    // 0x14
    int earlyMode;    // 0x18
    f32 preDelayTimeMax; // 0x1C
    int fusedMode;    // 0x20
    f32 fusedGain;    // 0x24
    f32 outGain;      // 0x28
};
struct AXFX_REVERBHI_EXP { u8 unk0[0x134]; };
extern "C" u32 AXFXReverbHiExpGetMemSize(AXFX_REVERBHI_EXP* reverb);
namespace detail {
class AxfxImpl {
public:
    static const u32 HEAP_SIZE_MIN = 0x68; /* header of the frame heap with alignment */
    bool CreateHeap(void* buffer, ulong size);
    void DestroyHeap();
    void* mHandle;      // 0x0
    u32 blocksTaken_;  // 0x4
};
} // namespace detail
class FxBase {
public:
    virtual ~FxBase() {}                                                                                                                      // 0x8
    virtual bool StartUp();                                                                                                                   // 0xC
    virtual void Shutdown();                                                                                                                  // 0x10
    virtual void UpdateBuffer(int channels, void** buffer, ulong size, SampleFormat format, f32 sampleRate, OutputMode mode) = 0; // 0x14
    virtual void OnChangeOutputMode();                                                                                                        // 0x18
    ut::LinkListNode mFxLink;                                                                                                                 // 0x4
};
class FxReverbHi : public FxBase {
public:
    virtual ~FxReverbHi();
    virtual bool StartUp();
    virtual void Shutdown();
    virtual void UpdateBuffer(int channels, void** buffer, ulong size, SampleFormat format, f32 sampleRate, OutputMode mode);
    virtual bool AssignWorkBuffer(void* buffer, u32 size); // 0x1C
    virtual void ReleaseWorkBuffer();                      // 0x20
    bool mActive;                 // 0xC
    detail::AxfxImpl mImpl;       // 0x10
    FxReverbHiParam mParam;       // 0x18
    AXFX_REVERBHI_EXP mAxfxParam; // 0x44
};
extern "C" const void* const nw4r_snd_FxReverbHi_vtable[];

/* ------------------------------------------------------------------ remote speaker */
typedef void (*WPADCallback)(s32 chan, s32 result);
extern "C" s32 WPADControlSpeaker(s32 chan, u32 command, WPADCallback callback);
class RemoteSpeaker {
public:
    enum SpeakerState { STATE_INVALID, STATE_EXEC_SPEAKER_ON, STATE_SPEAKER_ON, STATE_EXEC_SPEAKER_PLAY, STATE_SPEAKER_PLAY, STATE_EXEC_SPEAKER_OFF, STATE_SPEAKER_OFF };
    enum SpeakerCommand { COMMAND_NONE, COMMAND_SPEAKER_ON, COMMAND_SPEAKER_PLAY, COMMAND_SPEAKER_OFF };
    static void SpeakerOnCallback(long chan, long result);
    static void SpeakerPlayCallback(long chan, long result);
    static void SpeakerOffCallback(long chan, long result);
    void ExecCommand(SpeakerCommand command) {
        switch (command) {
        case COMMAND_NONE:
            return;
        case COMMAND_SPEAKER_ON:
            mValidCallbackFlag = true;
            mCommandBusyFlag = true;
            mState = STATE_EXEC_SPEAKER_ON;
            WPADControlSpeaker(mChannelIndex, 1, (WPADCallback)SpeakerOnCallback);
            break;
        case COMMAND_SPEAKER_PLAY:
            mValidCallbackFlag = true;
            mCommandBusyFlag = true;
            mState = STATE_EXEC_SPEAKER_PLAY;
            WPADControlSpeaker(mChannelIndex, 4, (WPADCallback)SpeakerPlayCallback);
            break;
        case COMMAND_SPEAKER_OFF:
            mValidCallbackFlag = true;
            mCommandBusyFlag = true;
            mState = STATE_EXEC_SPEAKER_OFF;
            WPADControlSpeaker(mChannelIndex, 0, (WPADCallback)SpeakerOffCallback);
            break;
        default:
            return;
        }
    }
    bool mInitFlag;                  // 0x0
    bool mPlayFlag;                  // 0x1
    bool mEnableFlag;                // 0x2
    bool mFirstEncodeFlag;           // 0x3
    bool mValidCallbackFlag;         // 0x4
    bool mCommandBusyFlag;           // 0x5
    volatile bool mContinueFlag;     // 0x6
    volatile bool mIntervalFlag;     // 0x7
    SpeakerState mState;             // 0x8
    SpeakerCommand mUserCommand;     // 0xC
    SpeakerCommand mInternalCommand; // 0x10
    u8 mEncodeInfo[0x20];            // 0x14
    int mChannelIndex;               // 0x34
    WPADCallback mWpadCallback;      // 0x38
};

/* ------------------------------------------------------------------ MML sequences */
namespace detail {
class MmlSeqTrack;
class MmlParser {
public:
    virtual void CommandProc(MmlSeqTrack* track, u32 command, s32 arg1, s32 arg2) const;                          // 0x8
    virtual Channel* NoteOnCommandProc(MmlSeqTrack* track, int key, int velocity, s32 length, bool tie) const; // 0xC
    static ulong ParseAllocTrack(const void* base, ulong offset, ulong* allocTrack);
};
class MmlSeqTrack : public SeqTrack {
public:
    void SetMmlParser(const MmlParser* parser) { mParser = parser; }
    const MmlParser* mParser; // 0xF4
};
class MmlSeqTrackAllocator : public SeqTrackAllocator {
public:
    virtual ~MmlSeqTrackAllocator();
    virtual SeqTrack* AllocTrack(SeqPlayer* player);
    virtual void FreeTrack(SeqTrack* track);
    virtual int GetAllocatableTrackCount() const;
    const MmlParser* mParser;             // 0x4
    InstancePool<MmlSeqTrack> mTrackPool; // 0x8
};
extern "C" {
extern const void* const lbl_802A3178[]; /* virtual table of MmlSeqTrack */
extern const void* const nw4r_snd_SeqTrack_vtable[];
SeqTrack* nw4r_snd_SeqTrack_ctor(SeqTrack* self);
MmlSeqTrack* nw4r_snd_MmlSeqTrack_ctor(MmlSeqTrack* self);
void nw4r_snd_MmlSeqTrackAllocator_Destroy(MmlSeqTrackAllocator* self, void* buffer, u32 size);
u32 nw4r_snd_MmlSeqTrackAllocator_Create(MmlSeqTrackAllocator* self, void* buffer, u32 size);
}
/* pool.Alloc() */
inline MmlSeqTrack* AllocMmlSeqTrack(InstancePool<MmlSeqTrack>& pool) {
    void* p = pool.AllocImpl();
    if (p == NULL) {
        return NULL;
    }
    MmlSeqTrack* track = static_cast<MmlSeqTrack*>(p);
    if (track != NULL) {
        track = nw4r_snd_MmlSeqTrack_ctor(track);
    }
    return track;
}
} // namespace detail

/* ------------------------------------------------------------------ sound archive player */
class SoundArchivePlayer;
namespace detail {
class FrameHeap {
public:
    bool Create(void* buffer, ulong size);
    void Destroy();
    void* mHandle; // 0x0
};
} // namespace detail
class SoundHeap {
public:
    virtual ~SoundHeap();
    u8 unk4[0x18];               // 0x4
    detail::FrameHeap mFrameHeap; // 0x1C
};
class SoundStartable {
public:
    enum StartResult {
        START_SUCCESS, START_ERR_LOW_PRIORITY, START_ERR_INVALID_LABEL_STRING, START_ERR_INVALID_SOUNDID, START_ERR_NOT_DATA_LOADED,
        START_ERR_NOT_ENOUGH_PLAYER_HEAP, START_ERR_CANNOT_OPEN_FILE, START_ERR_NOT_AVAILABLE, START_ERR_CANNOT_ALLOCATE_TRACK,
        START_ERR_NOT_ENOUGH_INSTANCE, START_ERR_INVALID_PARAMETER, START_ERR_INVALID_SEQ_START_LOCATION_LABEL, START_ERR_UNKNOWN = 0xFF
    };
    struct StartInfo {
        enum { ENABLE_START_OFFSET = 1, ENABLE_PLAYER_ID = 2, ENABLE_PLAYER_PRIORITY = 4, START_HAS_ACTOR_PLAYER = 8, START_HAS_SONG_INFO = 0x10 };
        enum StartOffsetType { START_OFFSET_TYPE_MILLISEC, START_OFFSET_TYPE_TICK, START_OFFSET_TYPE_SAMPLE };
        u32 enableFlag;                  // 0x0
        StartOffsetType startOffsetType; // 0x4
        int startOffset;                 // 0x8
        u32 playerId;                    // 0xC
        int playerPriority;              // 0x10
        int actorPlayerIndex;               // 0x14
        const void* seqSoundDataAddress; // 0x18
        const char* seqStartLabel;       // 0x1C
    };
    virtual ~SoundStartable();                                                                                                 // 0x8
    virtual StartResult detail_SetupSound(SoundHandle* handle, u32 soundId, bool holdFlag, const StartInfo* startInfo) = 0; // 0xC
    virtual u32 detail_ConvertLabelStringToSoundId(const char* label) = 0;                                                  // 0x10
};
class SoundArchivePlayer : public detail::DisposeCallback, public SoundStartable {
public:
    struct Group {
        const void* address;         // 0x0
        const void* waveDataAddress; // 0x4
    };
    struct SeqNoteOnCallback {
        const void* vtable;               // 0x0 (lbl_802A3380)
        SoundArchivePlayer* mSoundArchivePlayer; // 0x4
    };
    struct WsdCallback {
        const void* vtable;               // 0x0 (lbl_802A3370)
        SoundArchivePlayer* mSoundArchivePlayer; // 0x4
    };
    class FileManager {
    public:
        virtual const void* GetFileAddress(u32 fileId) = 0;         // 0x8
        virtual const void* GetFileWaveDataAddress(u32 fileId) = 0; // 0xC
    };
    const SoundArchive* mSoundArchive;                                  // 0x10
    detail::Util::Table<Group>* mGroupTable;                            // 0x14
    FileManager* mFileManager;                                          // 0x18
    SeqNoteOnCallback mSeqCallback;                                     // 0x1C
    WsdCallback mWsdCallback;                                           // 0x24
    detail::SeqTrackAllocator* mSeqTrackAllocator;                      // 0x2C
    detail::SeqUserprocCallback userCommandCallback_;                   // 0x30
    void* userCommandArg_;                                      // 0x34
    u32 mSoundPlayerCount;                                              // 0x38
    SoundPlayer* mSoundPlayers;                                         // 0x3C
    detail::SoundInstanceManager<detail::SeqSound> mSeqSoundManager;    // 0x40
    detail::SoundInstanceManager<detail::StrmSound> mStrmSoundManager;  // 0x68
    detail::SoundInstanceManager<detail::WaveSound> mWaveSoundManager;  // 0x90
    detail::MmlSeqTrackAllocator mMmlSeqTrackAllocator;                 // 0xB8
    detail::StrmBufferPool mStrmBufferPool;                             // 0xC4
    detail::MmlParser mMmlParser;                                       // 0xDC
    void* mSetupBufferAddress;                                          // 0xE0
    u32 mSetupBufferSize;                                               // 0xE4
};
extern "C" {
SoundStartable::StartResult nw4r_snd_SoundArchivePlayer_detail_SetupSoundImpl(SoundArchivePlayer* self, SoundHandle* handle, u32 soundId, detail::BasicSound::AmbientInfo* ambientInfo, SoundActor* actor, bool holdFlag, const SoundStartable::StartInfo* startInfo);
}

extern "C" {
bool nw4r_snd_SoundArchivePlayer_SetupMram(SoundArchivePlayer* self, const SoundArchive* archive, void* buffer, u32 size);
bool nw4r_snd_SoundArchivePlayer_SetupSoundPlayer(SoundArchivePlayer* self, const SoundArchive* archive, void** buffer, void* end);
detail::PlayerHeap* nw4r_snd_SoundArchivePlayer_CreatePlayerHeap(SoundArchivePlayer* self, void** buffer, void* end, u32 heapSize);
SoundPlayer* nw4r_snd_SoundPlayer_ctor(SoundPlayer* self);
SoundPlayer* nw4r_snd_SoundPlayer_dtor(SoundPlayer* self, int inCharge);
}

/* ------------------------------------------------------------------ sound system */
class SoundSystem {
public:
    enum { DEFAULT_DVD_THREAD_STACK_SIZE = 0x4000, DEFAULT_SOUND_THREAD_STACK_SIZE = 0x4000, WORK_SIZE = 0x1697C };
    struct SoundSystemParam {
        s32 soundThreadPriority;  // 0x0
        u32 soundThreadStackSize; // 0x4
        s32 dvdThreadPriority;    // 0x8
        u32 dvdThreadStackSize;   // 0xC
    };
    static bool IsInitializedSoundSystem();
    static void InitSoundSystem(const SoundSystemParam& param, void* workMem, ulong workBytes);
    static ulong GetRequiredMemSize(const SoundSystemParam& param);
};

/* ------------------------------------------------------------------ 3D sound */
class SoundActor {
public:
    ~SoundActor();
    void* vtable;                                // 0x0
    SoundArchivePlayer* mSoundArchivePlayer;     // 0x4
    detail::ExternalSoundPlayer mActorPlayers[4]; // 0x8
};
} // namespace snd
namespace math {
struct VEC3 { f32 x, y, z; };
} // namespace math
namespace snd {
class Sound3DManager;
class Sound3DListener {
public:
    f32 mMatrix[3][4];         // 0x0
    math::VEC3 mPosition;      // 0x30
    math::VEC3 mVelocity;      // 0x3C
    f32 mInteriorSize;         // 0x48
    f32 mMaxVolumeDistance;    // 0x4C
    f32 mUnitDistance;         // 0x50
    u8 unk54[8];               // 0x54
    ut::LinkListNode mLink;    // 0x5C
};
typedef ut::LinkList<Sound3DListener, 0x5C> Sound3DListenerList;
/* position and settings of one sound source */
struct Sound3DParam {
    enum { KEEP_VOLUME = 1, KEEP_PAN = 2, KEEP_FRONT_BACK = 4, KEEP_PRIORITY = 8 };
    math::VEC3 position; // 0x0
    math::VEC3 velocity; // 0xC
    u32 controlBits;        // 0x18
    u8 decayCurve;       // 0x1C
    u8 decayRatio;       // 0x1D
    u8 dopplerAmount;    // 0x1E
    u32 userParam;       // 0x20
    u32 soundUserParam;  // 0x24
};
class Sound3DCalculator {
public:
    struct CalcPanParam;
    static void CalcVolumeAndPriority(const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param, f32* volume, int* priority);
    static void CalcPan(const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param, const CalcPanParam& panParam, f32* pan, f32* surroundPan);
    static void CalcPitch(const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param, f32* pitch);
};
struct Sound3DCalculator::CalcPanParam {
    f32 stereoSpeakerAngle; // 0x0
    f32 frontSpeakerAngle;  // 0x4
    f32 rearSpeakerAngle;   // 0x8
    f32 initPan;            // 0xC
};
static const int OUTPUTS_PER_VOICE = 4;
/* SoundParam followed by the parameters of the single voices of the sound */
struct SoundAmbientParam {
    f32 volume;                                 // 0x0
    f32 pitch;                                  // 0x4
    f32 pan;                                    // 0x8
    f32 surroundPan;                            // 0xC
    f32 fxSend;                                 // 0x10
    f32 lpf;                                    // 0x14
    int priority;                               // 0x18
    VoiceOutParam voiceOutParam[OUTPUTS_PER_VOICE]; // 0x1C
    SoundAmbientParam() : volume(1.0f), pitch(1.0f), pan(0.0f), surroundPan(0.0f), fxSend(0.0f), lpf(0.0f), priority(0) {}
};
class Sound3DEngine {
public:
    enum { CALC_VOLUME = 1, CALC_PAN = 2, CALC_FRONT_BACK = 4, CALC_PRIORITY = 8, CALC_PITCH = 0x10, CALC_FIRST_PRIORITY = 0x1000000 };
    Sound3DEngine();
    virtual ~Sound3DEngine();                                                                                          // 0x8
    virtual void UpdateAmbientParam(const Sound3DManager* manager, const Sound3DParam* param, u32 soundId, int voiceOutCount,
                                    SoundAmbientParam* ambientParam); // 0xC
    virtual int GetAmbientPriority(const Sound3DManager* manager, const Sound3DParam* param, u32 soundId);       // 0x10
    virtual int GetRequiredVoiceOutCount(const Sound3DManager* manager, const Sound3DParam* param, u32 soundId); // 0x14
    /* only the parts that updateFlag selects */
    virtual void UpdateAmbientParamByFlag(const Sound3DManager* manager, const Sound3DParam* param, u32 soundId, u32 updateFlag,
                                          SoundAmbientParam* ambientParam); // 0x18
    Sound3DCalculator::CalcPanParam panSettings_; // 0x4
};
class Sound3DManager {
public:
    const Sound3DListenerList& Listeners() const { return listeners_; }
    int GetMaxPriorityReduction() const { return mMaxPriorityReduction; }
    const void* vtable;                 // 0x0
    const void* vtable2;                // 0x4
    detail::PoolImpl mParamPool;        // 0x8
    Sound3DListenerList listeners_;  // 0xC
    Sound3DEngine* positionalEngine_;      // 0x18
    int mMaxPriorityReduction;          // 0x1C
    f32 mPanRange;                      // 0x20
    f32 soundSpeed_;                 // 0x24
};
class Sound3DActor : public SoundActor {
public:
    u8 unk48[0xC];                // 0x48
    void* vtable2;                // 0x54
    Sound3DManager& mManager;     // 0x58
    SoundArchivePlayer* mSoundArchivePlayer3D; // 0x5C
    u32 mUserParam;               // 0x60
    math::VEC3 mPosition;         // 0x64
    math::VEC3 mVelocity;         // 0x70
    bool resetPending_;              // 0x7C
};

/* ------------------------------------------------------------------ C names of constructors */
namespace detail {
extern "C" {
extern const void* const nw4r_snd_BasicSound_vtable[];
extern const void* const nw4r_snd_WaveSound_vtable[];
extern const void* const nw4r_snd_SeqSound_vtable[];
extern const void* const nw4r_snd_SeqSound_SeqLoadTask_vtable[];
extern const void* const nw4r_snd_WsdPlayer_vtable[];
extern const void* const nw4r_snd_SeqPlayer_vtable[];
extern const void* const nw4r_snd_StrmPlayer_vtable[];
BasicPlayer* nw4r_snd_BasicPlayer_ctor(BasicPlayer* self);
WsdPlayer* nw4r_snd_WsdPlayer_ctor(WsdPlayer* self);
SeqPlayer* nw4r_snd_SeqPlayer_ctor(SeqPlayer* self);
SeqPlayer* nw4r_snd_SeqPlayer_dtor(SeqPlayer* self, int inCharge);
StrmPlayer* nw4r_snd_StrmPlayer_ctor(StrmPlayer* self);
BasicSound* nw4r_snd_BasicSound_ctor(BasicSound* self, int priority, int ambientPriority);
}
inline void InitNode(ut::LinkListNode& node) {
    node.mNext = NULL;
    node.mPrev = NULL;
}
/* the constructor of a list */
inline void InitList(ut::detail::LinkListImpl* list) {
    InitNode(list->mNode);
    list->mSize = 0;
    ut::LinkListNode* node = &list->mNode;
    node->mNext = node;
    node->mPrev = node;
}
/* the virtual tables of a player: BasicPlayer, DisposeCallback and SoundThread::PlayerCallback */
template <typename TPlayer> inline void SetPlayerVtables(TPlayer* player, const void* const* vtable) {
    SetVtable(player, vtable);
    *reinterpret_cast<const void**>(reinterpret_cast<u8*>(player) + 0xD8) = vtable + 9;
    *reinterpret_cast<const void**>(reinterpret_cast<u8*>(player) + 0xE4) = vtable + 14;
}
} // namespace detail

/* ------------------------------------------------------------------ preparing sounds in the SoundArchivePlayer */
namespace detail {
class SeqFileReader {
public:
    SeqFileReader(const void* seqData);
    const void* GetBaseAddress() const;
    bool ReadOffsetByLabel(const char* label, ulong* offset) const;
    const void* mHeader;    // 0x0
    const void* mDataBlock; // 0x4
};
} // namespace detail
extern "C" {
void SetMainOutVolume__Q44nw4r3snd6detail10BasicSoundFf(detail::BasicSound* self, f32 volume); /* really SetInitialVolume */
void nw4r_snd_BasicSound_SetRemoteFilter(detail::BasicSound* self, int remoteFilter);
void nw4r_snd_BasicSound_SetPanMode(detail::BasicSound* self, PanMode mode);
void SetPanCurve__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd8PanCurve(detail::BasicSound* self, PanCurve curve); /* really SetPanCurve */
void nw4r_snd_SeqSound_SetChannelPriority(detail::SeqSound* self, int priority);
void nw4r_snd_SeqSound_SetReleasePriorityFix(detail::SeqSound* self, bool flag);
void nw4r_snd_SeqSound_SetSeqUserprocCallback(detail::SeqSound* self, detail::SeqUserprocCallback callback, void* arg);
bool nw4r_snd_StrmSound_Prepare(detail::StrmSound* self, detail::StrmPlayer::StartOffsetType startType, int startOffset, ut::FileStream* fileStream);
void nw4r_snd_WaveSound_SetChannelPriority(detail::WaveSound* self, int priority);
void nw4r_snd_WaveSound_SetReleasePriorityFix(detail::WaveSound* self, bool flag);
const void* nw4r_snd_SoundArchivePlayer_detail_GetFileAddress(const SoundArchivePlayer* self, u32 fileId);
const void* detail_GetFileWaveDataAddress__Q34nw4r3snd18SoundArchivePlayerCFUl(const SoundArchivePlayer* self, u32 fileId);
ulong GetFreeSize__Q44nw4r3snd6detail10PlayerHeapCFv(const detail::PlayerHeap* self);
}
/* settings of the sound archive that every kind of sound has */
inline void SetCommonSoundParam(detail::BasicSound* sound, const SoundArchive::SoundInfo* info) {
    SetMainOutVolume__Q44nw4r3snd6detail10BasicSoundFf(sound, info->volume / 127.0f);
    nw4r_snd_BasicSound_SetRemoteFilter(sound, info->remoteFilter);
    nw4r_snd_BasicSound_SetPanMode(sound, info->panMode);
    SetPanCurve__Q44nw4r3snd6detail10BasicSoundFQ34nw4r3snd8PanCurve(sound, info->panCurve);
}

/* ------------------------------------------------------------------ sound bank */
namespace detail {
/* how a bank plays one note */
struct InstInfo {
    enum NoteEndAction { NOTE_END_RELEASES, NOTE_END_KEEPS_PLAYING };
    /* where the wave data is */
    struct WaveDataLocation {
        enum Type { WAVE_FOUND_BY_INDEX, WAVE_FOUND_BY_ADDRESS, WAVE_FOUND_BY_CALLBACK };
        Type type; // 0x0
        union {
            int index;
            const void* address;
            Channel::FindWaveCallback* callback;
        }; // 0x4
    };
    WaveDataLocation waveDataLocation; // 0x0
    u8 attack;                         // 0x8
    u8 hold;                           // 0x9
    u8 decay;                          // 0xA
    u8 sustain;                        // 0xB
    u8 release;                        // 0xC
    NoteEndAction noteEndAction;           // 0x10
    u8 alternateAssignId;              // 0x14
    u8 originalKey;                    // 0x15
    u8 pan;                            // 0x16
    u8 volume;                         // 0x17
    f32 tune;                          // 0x18
};
class BankFileReader {
public:
    const void* mHeader;         // 0x0
    const void* mDataBlock;      // 0x4
    const void* mWaveInfoBlock;  // 0x8
};
class Bank {
public:
    BankFileReader mBankReader;  // 0x0
    const void* mWaveDataAddress; // 0xC
};
} // namespace detail

} // namespace snd
} // namespace nw4r
#endif
