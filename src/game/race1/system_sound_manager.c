/* game/race1/system_sound_manager.c  0x8005B48C-0x8005B4F0. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

void *Memory_AllocAlignedMEM2(u32 size, s32 align);
M2C_UNK Memory_FreeMEM2Callback();
void *SoundManager_Alloc(u32 size);
void SoundManager_AllocAligned(void);
void SoundManager_Create(void);
void SoundManager_Free(void);
void SoundManager_ctor(void);
void SoundVec3_ctor(void);
extern s32 gSoundManager;
s32 operator_new(s32 arg0, s32 arg1);

/* 8005B48C size 0x8 likely: callback given to the sound system start, MEM2 allocation 80013B30 with align 0 | live: not reached */
/* Gets memory for the sound library: from MEM2, at an address that is a multiple of 32. */
void *SoundManager_Alloc(u32 size) {
    return Memory_AllocAlignedMEM2(size, 32);
}

/* 8005B494 size 0x4 likely: callback, jumps to the MEM2 allocation 80013B30 with caller align | live: ran only where expected */
#define Memory_AllocAlignedMEM2 ((M2C_UNK (*)())Memory_AllocAlignedMEM2)
void SoundManager_AllocAligned(void) {
    Memory_AllocAlignedMEM2();
}
#undef Memory_AllocAlignedMEM2

/* 8005B498 size 0x4 likely: callback, jumps to the MEM2 free 80013B88 | live: not reached */
void SoundManager_Free(void) {
    Memory_FreeMEM2Callback();
}

/* 8005B49C size 0xC likely: clears gSoundManager | live: ran only where expected */
void SoundManager_ctor(void) {
    gSoundManager = 0;
}

/* 8005B4A8 size 0x4 likely: empty element constructor for vector arrays | live: ran only where expected */
void SoundVec3_ctor(void) {

}

/* 8005B4AC size 0x44 proven: allocates 0xF24 bytes and stores gSoundManager */
#define SoundManager_ctor ((SoundManager * (*)(void))SoundManager_ctor)
void SoundManager_Create(void) {
    s32 var_r3;

    if ((s32) gSoundManager == 0) {
        var_r3 = operator_new(0xF24, 0);
        if (var_r3 != 0) {
            var_r3 = SoundManager_ctor();
        }
        gSoundManager = var_r3;
    }
}
#undef SoundManager_ctor
