/* game/menu/system_pad_err_task_part3.c  0x8011D45C-0x8011D5DC. File name and borders are suggestions; see docs/regions/menu.md. */
#include "wb/menu.h"

void CErrorWindow_Draw(CErrorWindow *self);
void CPadErrTask_CheckPads(CPadErrTask *self);
s32 CPadErrTask_Draw(CPadErrTask *self);
s32 CPadErrTask_Exec(CPadErrTask *self);
s32 CPadErrTask_ExecChild(void);
s32 CPadErrTask_ExecError(CPadErrTask *self);
s32 CPadErrTask_ExecPause(CPadErrTask *self);
void CPadErrTask_SetNeedConnect(CPadErrTask *self, s32 arg1, s8 arg2);
void CPadErrTask_SetWatch(CPadErrTask *self, s32 arg1, s8 arg2);

/* 8011D45C size 0x64 proven: vtable slot +44 of RTTI class CPadErrTask */
s32 CPadErrTask_Exec(CPadErrTask *self) {
    s32 temp_r0;

    temp_r0 = self->unk20;
    switch (temp_r0) {                              /* irregular */
    case 2:
    case 4:
        break;
    case 0:
        CPadErrTask_CheckPads(self);
        break;
    case 1:
        CPadErrTask_CheckPads(self);
        break;
    case 3:
        CPadErrTask_CheckPads(self);
        break;
    }
    return 0;
}

/* 8011D4C0 size 0x64 proven: vtable slot +48 of RTTI class CPadErrTask */
s32 CPadErrTask_ExecPause(CPadErrTask *self) {
    s32 temp_r0;

    temp_r0 = self->unk20;
    switch (temp_r0) {                              /* irregular */
    case 2:
    case 4:
        break;
    case 0:
        CPadErrTask_CheckPads(self);
        break;
    case 1:
        CPadErrTask_CheckPads(self);
        break;
    case 3:
        CPadErrTask_CheckPads(self);
        break;
    }
    return 0;
}

/* 8011D524 size 0x64 proven: vtable slot +4c of RTTI class CPadErrTask */
s32 CPadErrTask_ExecError(CPadErrTask *self) {
    s32 temp_r0;

    temp_r0 = self->unk20;
    switch (temp_r0) {                              /* irregular */
    case 2:
    case 4:
        break;
    case 0:
        CPadErrTask_CheckPads(self);
        break;
    case 1:
        CPadErrTask_CheckPads(self);
        break;
    case 3:
        CPadErrTask_CheckPads(self);
        break;
    }
    return 0;
}

/* 8011D588 size 0x34 proven: vtable slot +68 of RTTI class CPadErrTask */
s32 CPadErrTask_Draw(CPadErrTask *self) {
    if ((s32) self->unk24_[0] != 0) {
        CErrorWindow_Draw(self->window);
    }
    return 0;
}

/* 8011D5BC size 0x8 proven: vtable slot +70 of RTTI class CPadErrTask */
s32 CPadErrTask_ExecChild(void) {
    return 0;
}

/* 8011D5C4 size 0xC proven: +25[pad]: watch this pad */
void CPadErrTask_SetWatch(CPadErrTask *self, s32 arg1, s8 arg2) {
    self->watch[arg1] = (u8) arg2;
}

/* 8011D5D0 size 0xC tested: +29[pad]: report lost connection | live: set to 0 for pad 0 the pad error text ("Communications with the Wii Remote have been interrupted.") did not come when Pad_IsConnected gave 0; with 1 it did */
void CPadErrTask_SetNeedConnect(CPadErrTask *self, s32 arg1, s8 arg2) {
    self->needConnect[arg1] = (u8) arg2;
}
