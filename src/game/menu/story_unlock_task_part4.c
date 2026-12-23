/* game/menu/story_unlock_task_part4.c  0x801195E8-0x80119778. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CUnLockMenu_Draw(void *arg0);
s32 CUnLockMenu_Exec(void *arg0);
M2C_UNK CUnLockView_Draw(s32, s32, u8);
s32 CUnLockView_NextMessage(s32, M2C_UNK);
M2C_UNK CUnLockView_Update(s32);
M2C_UNK MenuData_Draw(s32);
s32 Pad_IsTrig(s32, s32, M2C_UNK);
s32 SceneManager_GetLayer(s32, M2C_UNK);
M2C_UNK SoundManager_Play(s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, f32, f32);
extern void *gGameData;
extern s32 gSoundManager;
extern s32 g_padManager;
extern s32 g_sceneManager;
extern f32 lbl_803B5350;

/* 801195E8 size 0xDC proven: A with 20 frame lock */
s32 CUnLockMenu_Exec(void *arg0) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_r31;

    var_r31 = 1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
    switch (temp_r0) {                              /* irregular */
    case 2:
        break;
    case 1:
        var_r31 = 1;
        if ((Pad_IsTrig(g_padManager, M2C_FIELD(gGameData, s32 *, 0x7B38), 0x800) != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x24) <= 0)) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, 1.0f, lbl_803B5350);
            if (CUnLockView_NextMessage(M2C_FIELD(arg0, s32 *, 4), 0x800) == -1) {
                var_r31 = 0;
            }
            M2C_FIELD(arg0, s32 *, 0x24) = 0x14;
        }
        temp_r3 = M2C_FIELD(arg0, s32 *, 0x24);
        if (temp_r3 > 0) {
            M2C_FIELD(arg0, s32 *, 0x24) = (s32) (temp_r3 - 1);
        }
        CUnLockView_Update(M2C_FIELD(arg0, s32 *, 4));
        break;
    }
    return var_r31;
}

/* 801196C4 size 0x58 proven: frame and view */
void CUnLockMenu_Draw(void *arg0) {
    SceneManager_GetLayer(g_sceneManager, 1);
    MenuData_Draw(M2C_FIELD(arg0, s32 *, 0));
    CUnLockView_Draw(M2C_FIELD(arg0, s32 *, 4), SceneManager_GetLayer(g_sceneManager, 0x12), M2C_FIELD(arg0, u8 *, 0x20));
}

/* 8011971C size 0x5C proven: writes RTTI vtable of CUnLockTask */
extern void *__vt__CUnLockTask[];

typedef struct CUnLockTask {
    MenuTask task;
    s32 group;
} CUnLockTask;

/* Sets up the unlock message task with an empty menu and no child task. group chooses which list of messages is
 * shown. */
CUnLockTask *CUnLockTask_ctor(CUnLockTask *self, s32 priority, s32 group) {
    CLwTask_ctor(&self->task.base, priority);
    self->task.base.vtable = __vt__CUnLockTask;
    self->group = group;
    self->task.menu = NULL;
    self->task.menuCommon = NULL;
    self->task.child = NULL;
    return self;
}
