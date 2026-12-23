/* lib/libs/nw4r_snd_snd_axmanager_3__801F6D44.c: AuxCallbackFunc__Q44nw4r3snd6detail9AxManagerFPvPv. Belongs to lib/libs/nw4r_snd_snd_axmanager_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801F6D44 size 0x3DC likely: NW4R snd object order (alphabetical), behaviour, call structure */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
/* The shared header only knows the outside of these two classes; the full ones follow below. */
#define AxManager AxManagerOutside
#include "wb/lib_r4g.h"
#undef AxManager

using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

extern "C" {
typedef void (*AXOutCallback)();
typedef void (*AXAuxCallback)(void* channels, void* context);
u32 OSGetTick();
void* memset(void* dst, int value, u32 size);
void AXSetMode(u32 mode);
void AXSetMasterVolume(u16 volume);
void AXSetAuxAReturnVolume(u16 volume);
void AXSetAuxBReturnVolume(u16 volume);
void AXSetAuxCReturnVolume(u16 volume);
void AXRegisterAuxACallback(AXAuxCallback callback, void* context);
void AXRegisterAuxBCallback(AXAuxCallback callback, void* context);
void AXRegisterAuxCCallback(AXAuxCallback callback, void* context);
}

#define SYNC_VOLUME 0x08        /* what the voices have to send to the DSP again */
#define SYNC_MIX    0x10

namespace nw4r {
namespace snd {
namespace detail {

/* Owner of the connection to the DSP library: overall volumes, output mode and effects. */
class AxManager {
public:
    typedef ut::LinkList<FxBase, 4> FxList;

    AxManager();
    ~AxManager();
    static AxManager& GetInstance() {
        static AxManager instance;
        return instance;
    }

    void Update();
    void SetOutputMode(OutputMode mode);
    OutputMode GetOutputMode() { return mOutputMode; }
    void ClearEffect(AuxBus bus, int frame);
    void ShutdownEffect(AuxBus bus);
    FxList& GetFxList(int bus) { return mFxList[bus]; }
    static void AuxCallbackFunc(void* channels, void* context);

    OutputMode mOutputMode;                     // 0x00
    void* mZeroBufferAddress;                   // 0x04
    ut::detail::LinkListImpl mCallbackList;     // 0x08
    AXOutCallback mNextAxRegisterCallback;      // 0x14
    bool mInitialized;                          // 0x18
    bool mUpdateVoicePrioFlag;                  // 0x19
    MoveValue<f32, int> mMasterVolume;          // 0x1C
    MoveValue<f32, int> mMainOutVolume;         // 0x2C
    MoveValue<f32, int> mVolumeForReset;        // 0x3C
    AXOutCallback mOldAidCallback;              // 0x4C
    s32 mResetReadyCounter;                     // 0x50
    MoveValue<f32, int> mAuxFadeVolume[AUX_BUS_NUM];    // 0x54
    MoveValue<f32, int> mAuxUserVolume[AUX_BUS_NUM];    // 0x84
    FxList mFxList[AUX_BUS_NUM];                // 0xB4
    AXAuxCallback mAuxCallback[AUX_BUS_NUM];    // 0xD8
    void* mAuxCallbackContext[AUX_BUS_NUM];     // 0xE4
    u8 mAuxSilentFrames[AUX_BUS_NUM];           // 0xF0: frames that stay silent after a new effect
    u32 mAuxProcessTicks[AUX_BUS_NUM];          // 0xF4: time the effects took last
};

#define CHANNEL_MAX          4
#define FRAME_BYTES          0x180      /* 96 samples of 32 bits per channel */
#define SAMPLE_RATE          32000.0f

/* The DSP library hands over the mix of one bus here, and the effects of that
   bus change it in place. */
void AxManager::AuxCallbackFunc(void* channels, void* context) {
    void** channelBuffers = static_cast<void**>(channels);
    int bus = reinterpret_cast<int>(context);
    void* buffer[CHANNEL_MAX];
    int channelCount;
    u32 startTick = OSGetTick();

    if (GetInstance().mOutputMode == OUTPUT_MODE_DPL2) {
        channelCount = 4;
        buffer[0] = channelBuffers[0];
        buffer[1] = channelBuffers[1];
        buffer[2] = channelBuffers[2];
        buffer[3] = channelBuffers[3];
    } else {
        channelCount = 3;
        buffer[0] = channelBuffers[0];
        buffer[1] = channelBuffers[1];
        buffer[2] = channelBuffers[2];
    }

    /* A new effect starts on silence. */
    if (GetInstance().mAuxSilentFrames[bus] != 0) {
        GetInstance().mAuxSilentFrames[bus]--;
        for (int i = 0; i < channelCount; i++) {
            memset(buffer[i], 0, FRAME_BYTES);
        }
        GetInstance().mAuxProcessTicks[bus] = OSGetTick() - startTick;
        return;
    }

    if (GetInstance().GetFxList(bus).IsEmpty()) {
        for (int i = 0; i < channelCount; i++) {
            memset(buffer[i], 0, FRAME_BYTES);
        }
        GetInstance().mAuxProcessTicks[bus] = OSGetTick() - startTick;
        return;
    }

    for (FxList::Iterator it = GetInstance().GetFxList(bus).GetBeginIter(); it != GetInstance().GetFxList(bus).GetEndIter(); ++it) {
        it->UpdateBuffer(channelCount, buffer, FRAME_BYTES, static_cast<SampleFormat>(0), SAMPLE_RATE, GetInstance().mOutputMode);
    }
    GetInstance().mAuxProcessTicks[bus] = OSGetTick() - startTick;
}

} // namespace detail
} // namespace snd
} // namespace nw4r
