/* game/race2/menu_menu_data_part2.c  0x8009DB5C-0x8009DCD4. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

s32 File_GetData(void *arg0);
void MenuBaseView_Draw(s32 *arg0);
M2C_UNK MenuBaseView_SetHelpText(s32);
M2C_UNK MenuBaseView_SetHelpVisible(s32);
M2C_UNK MenuBaseView_SetTitle(s32);
void MenuBaseView_Update(void *arg0);
void MenuData_Draw(MenuData *self);
s32 MenuData_GetFile(MenuData *self, s32 arg1);
s32 MenuData_IsReady(s32 *arg0);
void MenuData_PlayBgm(MenuData *self, u8 arg1);
void MenuData_SetHelpText(void *arg0);
void MenuData_SetHelpVisible(void *arg0);
void MenuData_SetTitle(void *arg0);
void MenuData_StopBgm(MenuData *self);
void SoundManager_Play(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0, f32 farg1);
u8 *SoundManager_Stop(void *arg0, u32 *arg1, s32 arg2);
extern s32 *gSoundManager;
extern f32 lbl_803B35A0;

/* 8009DB5C size 0x14 proven: state == 3 */
s32 MenuData_IsReady(s32 *arg0) {
    return (*arg0 - 3) == 0;
}

/* 8009DB70 size 0x10 proven: File_GetData of file n */
s32 MenuData_GetFile(MenuData *self, s32 arg1) {
    return File_GetData(self->file[arg1]);
}

/* 8009DB80 size 0x38 proven: forwards update and draw of the frame */
void MenuData_Draw(MenuData *self) {
    MenuBaseView_Update(self->frame);
    MenuBaseView_Draw((s32 *) self->frame);
}

/* 8009DBB8 size 0x8 likely: frame+B0 text | live: ran only where expected */
void MenuData_SetTitle(void *arg0) {
    MenuBaseView_SetTitle(M2C_FIELD(arg0, s32 *, 0xC));
}

/* 8009DBC0 size 0x8 tested: frame+B4 text, resets scroll | live: main menu, off: cursor moves to Matchup Mode but the help line keeps the Grand Prix text */
void MenuData_SetHelpText(void *arg0) {
    MenuBaseView_SetHelpText(M2C_FIELD(arg0, s32 *, 0xC));
}

/* 8009DBC8 size 0x8 likely: frame+AC flag | live: ran only where expected */
void MenuData_SetHelpVisible(void *arg0) {
    MenuBaseView_SetHelpVisible(M2C_FIELD(arg0, s32 *, 0xC));
}

/* 8009DBD0 size 0xC4 proven: plays SE/BGM 5 or 6 by argument */
void MenuData_PlayBgm(MenuData *self, u8 arg1) {
    s32 var_r5;

    var_r5 = 0;
    if ((s32) self->bgmHandle != 0) {
        if (arg1 != (u8) self->bgmKind) {
            SoundManager_Stop(gSoundManager, (u32 *) &self->bgmHandle, 0x1E);
            var_r5 = 1;
        }
    } else {
        var_r5 = 1;
    }
    if (var_r5 != 0) {
        if ((s32) arg1 != 0) {
            SoundManager_Play(gSoundManager, 6, (s32) &self->bgmHandle, 0, 0, 1.0f, lbl_803B35A0);
        } else {
            SoundManager_Play(gSoundManager, 5, (s32) &self->bgmHandle, 0, 0, 1.0f, lbl_803B35A0);
        }
        self->bgmKind = arg1;
    }
}

/* 8009DC94 size 0x40 proven: fades out the handle at +14 */
#define gSoundManager (*(void * *)&gSoundManager)
void MenuData_StopBgm(MenuData *self) {
    SoundManager_Stop(gSoundManager, (u32 *) &self->bgmHandle, 0x14);
    self->bgmHandle = 0;
}
#undef gSoundManager
