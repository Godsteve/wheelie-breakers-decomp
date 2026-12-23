/* game/engine/system_system.c  0x800162CC-0x80016458. File name and borders are suggestions; see docs/regions/engine.md. */
#include "wb/engine.h"

s32 SaveDataManager_GetStatus(void *arg0);
void SoundManager_StopAll(void *arg0);
void System_Create(void);
void System_PowerCallback(void);
void System_ResetCallback(void);
void VISetBlack(s32 arg0);
extern void *gSaveDataManager;
extern void *gSoundManager;
extern void *g_homeButton;
extern void *g_system;
s32 operator_new(s32 arg0, s32 arg1);

/* 800162CC size 0x90 proven: registered with OSSetResetCallback, requests exit mode 0 */
void System_ResetCallback(void) {
    void *temp_r31;

    temp_r31 = g_system;
    M2C_FIELD(temp_r31, s32 *, 8) = 0;
    M2C_FIELD(temp_r31, s32 *, 0xC) = 0;
    if (((void *) gSaveDataManager != NULL) && (SaveDataManager_GetStatus(gSaveDataManager) == 1)) {
        M2C_FIELD(temp_r31, s32 *, 0xC) = 1;
    }
    if (((s32) M2C_FIELD(temp_r31, s32 *, 0xC) == 0) && ((s32) M2C_FIELD(temp_r31, u8 *, 0x18) == 0)) {
        M2C_FIELD(g_homeButton, s8 *, 0x64) = 0;
        SoundManager_StopAll(gSoundManager);
        VISetBlack(1);
        M2C_FIELD(temp_r31, s32 *, 0xC) = 2;
    }
}

/* 8001635C size 0x94 proven: registered with OSSetPowerCallback, requests exit mode 2 */
void System_PowerCallback(void) {
    void *temp_r31;

    temp_r31 = g_system;
    M2C_FIELD(temp_r31, s32 *, 8) = 2;
    M2C_FIELD(temp_r31, s32 *, 0xC) = 0;
    if (((void *) gSaveDataManager != NULL) && (SaveDataManager_GetStatus(gSaveDataManager) == 1)) {
        M2C_FIELD(temp_r31, s32 *, 0xC) = 1;
    }
    if (((s32) M2C_FIELD(temp_r31, s32 *, 0xC) == 0) && ((s32) M2C_FIELD(temp_r31, u8 *, 0x18) == 0)) {
        M2C_FIELD(g_homeButton, s8 *, 0x64) = 0;
        SoundManager_StopAll(gSoundManager);
        VISetBlack(1);
        M2C_FIELD(temp_r31, s32 *, 0xC) = 2;
    }
}

/* 800163F0 size 0x68 proven: allocates singleton 803B1E90 */
#define g_system (*(s32 *)&g_system)
void System_Create(void) {
    s32 temp_r3;

    if ((s32) g_system == 0) {
        temp_r3 = operator_new(0x1C, 0);
        if (temp_r3 != 0) {
            M2C_FIELD(temp_r3, s32 *, 4) = 0;
            M2C_FIELD(temp_r3, s8 *, 0) = 1;
            M2C_FIELD(temp_r3, s8 *, 1) = 0;
            M2C_FIELD(temp_r3, s8 *, 2) = 0;
            M2C_FIELD(temp_r3, s32 *, 0xC) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x11) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x10) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x18) = 0;
        }
        g_system = temp_r3;
    }
}
#undef g_system
