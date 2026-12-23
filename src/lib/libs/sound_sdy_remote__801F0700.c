/* lib/libs/sound_sdy_remote__801F0700.c: Sdy_ExecConnectRemoteSpeaker. Belongs to lib/libs/sound_sdy_remote.c, kept apart because its declarations differ from its neighbours'. */
/* 801F0700 size 0x48 likely: case 0x20 of execute table, RemoteSpeaker Setup */
#include "wb/libs.h"

typedef struct SdyVec3 {
    f32 x, y, z;
} SdyVec3;

typedef struct SoundHandle {
    struct NwBasicSound *sound;
} SoundHandle;

/* one of the 0x100 slots of the sound thread; the game threads look at them too, so the plain fields are volatile */
typedef struct SdyReq { /* size 0x50 */
    /* 0x00 */ volatile u32 type;
    /* 0x04 */ volatile u32 handle;
    /* 0x08 */ volatile u32 soundId;
    /* 0x0C */ volatile u8 playerNo;
    /* 0x0D */ volatile u8 state;            /* 1 new, 2 started, 3 and 4 playing, 5 failed */
    /* 0x10 */ volatile s32 arg;
    /* 0x14 */ volatile f32 volume;
    /* 0x18 */ volatile u8 category;
    /* 0x1C */ SoundHandle sound;
    /* 0x20 */ struct NwSound3DActor *actor;
    /* 0x24 */ SdyVec3 position;
    /* 0x30 */ SdyVec3 target;
    /* 0x3C */ SdyVec3 up;
    /* 0x48 */ volatile u32 flags;
    /* 0x4C */ volatile u8 auxLevel;
} SdyReq;

void Sdy_Lock(void);
void Sdy_Unlock(void);
struct RemoteSpeakerManager *GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(void);
struct RemoteSpeaker *GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(struct RemoteSpeakerManager *self, s32 channel);
s32 Setup__Q34nw4r3snd13RemoteSpeakerFPFll_v(struct RemoteSpeaker *self, void (*callback)(s32 channel, s32 result));
void Sdy_RemoteSpeakerConnectCallback(s32 channel, s32 result);

/* Sound thread: turns the speaker of a Wii Remote on. arg of the request is the number of the remote. A
 * callback tells when it is done. */
void Sdy_ExecConnectRemoteSpeaker(SdyReq *req) {
    s32 channel = req->arg;
    Sdy_Lock();
    Setup__Q34nw4r3snd13RemoteSpeakerFPFll_v(GetRemoteSpeaker__Q44nw4r3snd6detail20RemoteSpeakerManagerFi(GetInstance__Q44nw4r3snd6detail20RemoteSpeakerManagerFv(), channel), Sdy_RemoteSpeakerConnectCallback);
    Sdy_Unlock();
}
