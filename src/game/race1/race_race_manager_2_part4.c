/* game/race1/race_race_manager_2_part4.c  0x800416CC-0x800417EC. File name and borders are suggestions; see docs/regions/race1.md. */
#include "wb/race1.h"

M2C_UNK RaceCamera_RequestMode(s32, M2C_UNK);
M2C_UNK RaceCamera_StartSummon(s32, s32);
void RaceCutinHud_PlayMc(void *arg0, s32 arg1);
s32 RaceManager_GetCharacterId(s32 *arg0, s32 arg1);
s32 RaceManager_GetMode(s32 **arg0);
void RaceManager_RequestNavi(void *arg0);
void RaceManager_ResetCameraMode(RaceManager *self, s32 arg1);
void RaceManager_SetCutinHudVisible(RaceManager *self, s32 arg1);
void RaceManager_StartScreenDarken(RaceManager *self, s32 arg1, s8 arg2);
void RaceManager_StartSummonCamera(void *arg0, s32 arg1, s32 arg2);
M2C_UNK RaceVoice_RequestNavi(s32);

/* 800416CC size 0xC proven: returns setup->mode, the value every mode switch in the race tests */
s32 RaceManager_GetMode(s32 **arg0) {
    return **arg0;
}

/* 800416D8 size 0x64 tested: switches the camera of a human racer to the summon camera | live: off: camera stays behind the racer at a summon */
void RaceManager_StartSummonCamera(void *arg0, s32 arg1, s32 arg2) {
    void *temp_r31;

    if (((s32) M2C_FIELD(arg0, u8 *, 0xFC) == 0) && (arg1 >= 0) && (arg1 < (s32) M2C_FIELD(arg0, s32 *, 0xE0))) {
        temp_r31 = arg0 + (arg1 * 4);
        RaceCamera_StartSummon(M2C_FIELD(temp_r31, s32 *, 0x30), arg2);
        RaceCamera_RequestMode(M2C_FIELD(temp_r31, s32 *, 0x30), 3);
    }
}

/* 8004173C size 0x38 tested: sets camera mode 0 for the racer | live: off: camera stays on the monster after the summon */
#define RaceCamera_RequestMode ((void (*)(void *arg0, s32 arg1))RaceCamera_RequestMode)
void RaceManager_ResetCameraMode(RaceManager *self, s32 arg1) {
    if (((s32) self->replayMode == 0) && (arg1 >= 0) && (arg1 < (s32) self->cameraCount)) {
        RaceCamera_RequestMode(self->cameras[arg1], 0);
    }
}
#undef RaceCamera_RequestMode

/* 80041774 size 0x3C tested: sets the per-view darken fields +0x2DE/+0x2E2/+0x2E8=120 frames | live: human retires in survival: picture darkens; off: it does not */
void RaceManager_StartScreenDarken(RaceManager *self, s32 arg1, s8 arg2) {
    if ((arg1 < (s32) self->cameraCount) && ((s32) self->darkenActive[arg1] == 0)) {
        self->darkenActive[arg1] = 1;
        self->darkenTimer[arg1] = 0x78;
        self->darkenKind[arg1] = (u8) arg2;
    }
}

/* 800417B0 size 0x20 tested: calls 80121A70 on HUD part +0x98 with 1 or 2; called by the commentary code | live: off: the window of the MC/navigator does not appear */
void RaceManager_SetCutinHudVisible(RaceManager *self, s32 arg1) {
    void *temp_r3;

    temp_r3 = self->hud->message;
    if (arg1 != 0) {
        RaceCutinHud_PlayMc(temp_r3, 1);
        return;
    }
    RaceCutinHud_PlayMc(temp_r3, 2);
}

/* 800417D0 size 0x8 likely: tail call to RaceVoice_RequestNavi 800A3F5C on +0x48 | live: not reached */
void RaceManager_RequestNavi(void *arg0) {
    RaceVoice_RequestNavi(M2C_FIELD(arg0, s32 *, 0x48));
}

/* 800417D8 size 0x14 tested: returns setup racer entry character id (0x34 stride) | live: forced to return 5: face in the cut-in of a card user becomes character 5 */
s32 RaceManager_GetCharacterId(s32 *arg0, s32 arg1) {
    return M2C_FIELD((*arg0 + (arg1 * 0x34)), s32 *, 0x30);
}
