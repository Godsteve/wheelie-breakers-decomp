/* lib/libs/nw4r_snd_snd_disposecallbackmanager__801FDE90.c: DisposeWave__Q44nw4r3snd6detail22DisposeCallbackManagerFPvUlPv. Belongs to lib/libs/nw4r_snd_snd_disposecallbackmanager.c, kept apart because its declarations differ from its neighbours'. */
/* 801FDE90 size 0x13C likely: object order, called from heap free callbacks */
#include "wb/libs.h"

/* wb-flags: -ipa file -inline auto -fp_contract off -Cpp_exceptions off -use_lmw_stmw off */
#pragma cplusplus on
/* The shared header only knows the outside of this class; the full one follows below. */
#define DisposeCallbackManager DisposeCallbackManagerOutside
#include "wb/lib_r4g.h"
#undef DisposeCallbackManager

using namespace nw4r;
using namespace nw4r::snd;
using namespace nw4r::snd::detail;

typedef unsigned long ulong;     /* the library's own 32-bit type; it is part of the symbol names */

namespace nw4r {
namespace snd {
namespace detail {

/* Tells every part of the library that plays from memory when a block of that
   memory is about to be given back, so that nothing goes on reading it. */
class DisposeCallbackManager {
public:
    typedef ut::LinkList<DisposeCallback, 0> CallbackList;

    ~DisposeCallbackManager();
    static DisposeCallbackManager& GetInstance() {
        ut::InterruptState lock = ut::LockInterrupts();
        static DisposeCallbackManager instance;
        lock.Unlock();
        return instance;
    }

    void Dispose(void* memory, ulong size, void* arg);
    void DisposeWave(void* memory, ulong size, void* arg);

    CallbackList mCallbackList;     // 0x0
};

/* Keeps the sound thread out for as long as the object lives. */
class SoundThreadStop {
public:
    SoundThreadStop() { SoundThread::GetInstance().Lock(); }
    ~SoundThreadStop() { SoundThread::GetInstance().Unlock(); }
};

/* Called when memory with sample data is freed. */
void DisposeCallbackManager::DisposeWave(void* memory, ulong size, void* arg) {
    const void* start = memory;
    const void* end = static_cast<u8*>(memory) + size;
    SoundThreadStop stop;

    for (CallbackList::Iterator it = GetInstance().mCallbackList.GetBeginIter(); it != GetInstance().mCallbackList.GetEndIter();) {
        /* Move on first: the callback may take itself out of the list. */
        CallbackList::Iterator current = it++;
        current->InvalidateWaveData(start, end);
    }
}

} // namespace detail
} // namespace snd
} // namespace nw4r
