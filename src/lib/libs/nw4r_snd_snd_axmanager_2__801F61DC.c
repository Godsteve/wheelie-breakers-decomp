/* lib/libs/nw4r_snd_snd_axmanager_2__801F61DC.c: Update__Q44nw4r3snd6detail9AxManagerFv. Belongs to lib/libs/nw4r_snd_snd_axmanager_2.c, kept apart because its declarations differ from its neighbours'. */
/* 801F61DC size 0x3D4 likely: NW4R snd object order (alphabetical), behaviour, call structure */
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

#define AX_VOLUME_FULL 32768.0f

/* Moves all fading volumes on by one frame and hands them to the DSP library. */
void AxManager::Update() {
    for (int bus = 0; bus < AUX_BUS_NUM; bus++) {
        bool changed = false;

        if (!mAuxUserVolume[bus].IsFinished()) {
            mAuxUserVolume[bus].Update();
            changed = true;
        }
        if (!mAuxFadeVolume[bus].IsFinished()) {
            mAuxFadeVolume[bus].Update();
            /* ClearEffect lets the effects fade out first; now they can go. */
            if (mAuxFadeVolume[bus].IsFinished()) {
                ShutdownEffect(static_cast<AuxBus>(bus));
            }
            changed = true;
        }

        if (changed) {
            f32 volume = 1.0f;
            volume *= ut::Clamp(mAuxUserVolume[bus].GetValue(), 0.0f, 1.0f);
            volume *= ut::Clamp(mAuxFadeVolume[bus].GetValue(), 0.0f, 1.0f);
            u16 axVolume = AX_VOLUME_FULL * volume;

            switch (bus) {
            case AUX_A:
                AXSetAuxAReturnVolume(axVolume);
                break;
            case AUX_B:
                AXSetAuxBReturnVolume(axVolume);
                break;
            case AUX_C:
                AXSetAuxCReturnVolume(axVolume);
                break;
            }
        }
    }

    if (!mMasterVolume.IsFinished()) {
        mMasterVolume.Update();
        VoiceManager::GetInstance().UpdateAllVoicesSync(SYNC_VOLUME);
    }
    if (!mVolumeForReset.IsFinished()) {
        mVolumeForReset.Update();
    }
    if (!mMainOutVolume.IsFinished()) {
        mMainOutVolume.Update();
    }

    f32 volume = mMainOutVolume.GetValue();
    volume *= mVolumeForReset.GetValue();
    volume = ut::Clamp(volume, 0.0f, 1.0f);
    AXSetMasterVolume(AX_VOLUME_FULL * volume);
}

} // namespace detail
} // namespace snd
} // namespace nw4r
