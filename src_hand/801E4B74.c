#pragma cplusplus on
extern "C" {
#define SDY_SLEEP_MS(ms) OSSleepTicks((s64)(ms) * (*(u32 *)0x800000F8 / 4 / 1000))

extern volatile u8 lbl_803B2814; /* 1 = main thread keeps running */
void OSSleepTicks(s64 ticks);
s32 Sdy_InitEffectProcess(void);
void Sdy_AcceptCommands(void);
void Sdy_ExecuteRequests(void);
bool IsInitializedSoundSystem__Q34nw4r3snd11SoundSystemFv(void);
void nw4r_snd_SoundSystem_InitSoundSystem_priority(s32 soundThreadPriority, s32 dvdThreadPriority);
void Debug_SetWarningFlag__Q24nw4r3sndFQ34nw4r3snd16DebugWarningFlagb(s32 flag, bool enable);

/* The sound thread. It starts the sound library if needed, then about once a frame takes new orders from the
 * ring and carries out the requests, until the driver is shut down. arg is not used. */
void *Sdy_MainThread(void *arg) {
    /* start the library with thread priorities 3 and 2 and wait for it */
    if (IsInitializedSoundSystem__Q34nw4r3snd11SoundSystemFv() != true) {
        nw4r_snd_SoundSystem_InitSoundSystem_priority(3, 2);
        while (IsInitializedSoundSystem__Q34nw4r3snd11SoundSystemFv() != true) {
            SDY_SLEEP_MS(3);
        }
    }
    /* no warnings of the kind 0 */
    Debug_SetWarningFlag__Q24nw4r3sndFQ34nw4r3snd16DebugWarningFlagb(0, false);
    Sdy_InitEffectProcess();
    /* 17 ms is about one frame */
    while (lbl_803B2814 == 1) {
        Sdy_AcceptCommands();
        Sdy_ExecuteRequests();
        SDY_SLEEP_MS(17);
    }
    return NULL;
}
}
#pragma cplusplus reset
