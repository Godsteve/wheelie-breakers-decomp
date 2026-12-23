/* game/race2/menu_menu_data__8009D97C.c: MenuData_Update. Belongs to game/race2/menu_menu_data.c, kept apart because its declarations differ from its neighbours'. */
/* 8009D97C size 0x1E0 proven: opens Menu/menudata_LZ.bin, waits, creates frame 800AB6A0, plays BGM 5 */
#include "wb/race2.h"

#pragma use_lmw_stmw off
#pragma dont_inline off
#pragma inline_depth(8)
void *operator_new(u32 size, s32 heap);
extern void *gSoundManager;
void SoundManager_Play(void *self, u32 seId, void *owner, s32 loop, s32 lastArg, f32 volume, f32 pitch);
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
extern GameData *gGameData;
extern MenuData *gMenuData;
extern void *gFontMgr;
extern const char sMenuDataPaths[2][0x80];
void *File_ctorEx(void *self, const char *path, u8 heap, u8 loop, s8 lastArg);
u32 File_GetSize(void *self);
s32 File_IsLoaded(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void CNowLoadingTask_Show(void *task);
void CNowLoadingTask_Hide(void *task);
void *MenuBaseView_ctor(void *self);
void MenuBaseView_Load(void *self, MenuData *menuData);
void MenuBaseView_Start(void *self);
void SoundManager_Stop(void *self, s32 *handle, s32 frames);

static inline void MenuData_LoadFiles(MenuData *self) {
    s32 i;

    if (self->state == 1) {
        if (self->flag10 != 0) {
            for (i = 0; i < 2; i++) {
                s32 isFirst = 0;
                void *file;
                if (i == 0) {
                    isFirst = 1;
                }
                file = operator_new(0x10C, 1);
                if (file != NULL) {
                    file = File_ctorEx(file, sMenuDataPaths[i], 1, isFirst, 1);
                }
                self->file[i] = file;
                File_GetSize(self->file[i]);
            }
        }
        self->state = 2;
        CNowLoadingTask_Show(gGameData->unk7B30);
    }
}

static inline void MenuData_PlayBgm(MenuData *self) {
    s32 start = 0;

    if (self->bgmHandle != 0) {
        if (self->bgmKind != 0) {
            SoundManager_Stop(gSoundManager, &self->bgmHandle, 30);
            start = 1;
        }
    } else {
        start = 1;
    }
    if (start != 0) {
        SoundManager_Play(gSoundManager, 5, (s32) &self->bgmHandle, 0, 0, lbl_803B2FA8, 1.0f);
        self->bgmKind = 0;
    }
}

/* Loads the shared menu data step by step: state 1 starts the loading, 2 waits for files and fonts, 3 is ready.
 * Then the menu frame is created, the music starts and the "now loading" picture goes away. */
void MenuData_Update(MenuData *self) {
    if (self->state == 1) {
        MenuData_LoadFiles(self);
    } else if (self->state == 2) {
        s32 isLoaded = 1;
        s32 i;

        for (i = 0; i < 2; i++) {
            if (File_IsLoaded(self->file[i]) == 0) {
                isLoaded = 0;
            }
        }
        if (FontMgr_IsFontLoaded(gFontMgr, 1) == 0) {
            isLoaded = 0;
        }
        if (FontMgr_IsFontLoaded(gFontMgr, 2) == 0) {
            isLoaded = 0;
        }
        if (isLoaded != 0) {
            void *frame;
            self->state = 3;
            frame = operator_new(0xD0, 1);
            if (frame != NULL) {
                frame = MenuBaseView_ctor(frame);
            }
            self->frame = frame;
            MenuBaseView_Load(self->frame, gMenuData);
            MenuBaseView_Start(self->frame);
            MenuData_PlayBgm(self);
            CNowLoadingTask_Hide(gGameData->unk7B30);
        }
    }
}
