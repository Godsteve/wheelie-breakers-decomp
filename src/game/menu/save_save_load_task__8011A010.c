/* game/menu/save_save_load_task__8011A010.c: CSaveLoadTask_Exec. Belongs to game/menu/save_save_load_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011A010 size 0xC4 proven: vtable slot +44 of RTTI class CSaveLoadTask */
#include "wb/menu.h"

#pragma cplusplus on
class Obj10 {
public:
    u8 data[0x10];
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
};
extern "C" {
void CSaveLoadTask_ExecCreate(CSaveLoadTask *self);
void CSaveLoadTask_ExecLoad(CSaveLoadTask *self);
void CSaveLoadTask_ExecSave(CSaveLoadTask *self);
void CSaveLoadTask_ExecSavePlain(CSaveLoadTask *self);
void CSaveLoadTask_SetError(CSaveLoadTask *, s32);
s32 SaveDataManager_GetErrorKind(void *manager);
extern void *gSaveDataManager;
/* Runs one frame of the save and load task in its present mode, and ends the task when the work is done. */
s32 CSaveLoadTask_Exec(CSaveLoadTask *self) {
    s32 currentMode;

    currentMode = self->mode;
    switch (currentMode) {                              /* irregular */
    /* save */
    case 0:
        CSaveLoadTask_ExecSave((CSaveLoadTask *) self);
        break;
    /* save without asking when something goes wrong */
    case 1:
        CSaveLoadTask_ExecSavePlain((CSaveLoadTask *) self);
        break;
    /* load */
    case 2:
        CSaveLoadTask_ExecLoad((CSaveLoadTask *) self);
        break;
    /* create the save file */
    case 3:
        CSaveLoadTask_ExecCreate((CSaveLoadTask *) self);
        break;
    /* an error that cannot be left: only show its message again after the window was used for a controller error */
    case 4:
        if ((s32) self->unk28 != 0) {
            self->unk28 = 0;
            CSaveLoadTask_SetError((CSaveLoadTask *) self, SaveDataManager_GetErrorKind((void *) gSaveDataManager));
        }
        break;
    }
    if ((s32) self->done != 0) {
        ((Obj10 *) self)->f28();
    }
    return 0;
}
}
#pragma cplusplus reset
