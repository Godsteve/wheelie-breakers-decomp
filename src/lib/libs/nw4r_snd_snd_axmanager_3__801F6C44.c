/* lib/libs/nw4r_snd_snd_axmanager_3__801F6C44.c: ShutdownEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBus. Belongs to lib/libs/nw4r_snd_snd_axmanager_3.c, kept apart because its declarations differ from its neighbours'. */
/* 801F6C44 size 0x100 likely: NW4R snd object order (alphabetical), behaviour, call structure */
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

/* Stops and removes all effects of a bus. */
void AxManager::ShutdownEffect(AuxBus bus) {
    ut::AutoInterruptLock lock;
    FxList& list = mFxList[bus];

    if (list.IsEmpty()) {
        return;
    }

    for (FxList::Iterator it = list.GetBeginIter(); it != list.GetEndIter(); ++it) {
        it->Shutdown();
    }
    list.Clear();

    switch (bus) {
    case AUX_A:
        AXRegisterAuxACallback(NULL, NULL);
        mAuxProcessTicks[AUX_A] = 0;
        break;
    case AUX_B:
        AXRegisterAuxBCallback(NULL, NULL);
        mAuxProcessTicks[AUX_B] = 0;
        break;
    case AUX_C:
        AXRegisterAuxCCallback(NULL, NULL);
        mAuxProcessTicks[AUX_C] = 0;
        break;
    }
}

} // namespace detail
} // namespace snd
} // namespace nw4r
