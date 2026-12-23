/* game/race2/menu_menu_data.c  0x8009D7FC-0x8009D97C. File name and borders are suggestions; see docs/regions/race2.md. */
#include "wb/race2.h"

void *File_dtor(void *arg0, s32 arg1);
void *MenuBaseView_dtor(void *arg0, s32 arg1);
void MenuData_Create(void);
void MenuData_Destroy(void);
void MenuData_Load(s32 *arg0);
void MenuData_LoadWithBgm(MenuData *self);
void *MenuData_dtor(MenuData *self, s32 freeMemory);
u8 *SoundManager_Stop(void *arg0, u32 *arg1, s32 arg2);
void __dl__FPv(s32 arg0);
extern s32 gMenuData;
extern void *gSoundManager;
s32 operator_new(s32 arg0, s32 arg1);

/* 8009D7FC size 0xB0 proven: closes two files, deletes MenuFrame, stops BGM */
/* Destructor of the shared menu data. Deletes the two files and the menu frame and fades the menu music out
 * over 20 frames; with freeMemory above 0 the object itself too. */
void *MenuData_dtor(MenuData *self, s32 freeMemory) {
    MenuData *fileSlot;
    s32 fileNo;
    void *oldFile;
    void *oldFrame;

    if (self != NULL) {
        fileSlot = self;
        fileNo = 0;
        do {
            oldFile = fileSlot->file[0];
            if (oldFile != NULL) {
                File_dtor(oldFile, 1);
                fileSlot->file[0] = NULL;
            }
            fileNo += 1;
            fileSlot = (MenuData *)((s8 *)fileSlot + 4);
        } while (fileNo < 2);
        oldFrame = self->frame;
        if (oldFrame != NULL) {
            MenuBaseView_dtor(oldFrame, 1);
            self->frame = NULL;
        }
        SoundManager_Stop(gSoundManager, (u32 *) &self->bgmHandle, 0x14);
        self->bgmHandle = 0;
        if (freeMemory > 0) {
            __dl__FPv((s32) self);
        }
    }
    return self;
}

/* 8009D8AC size 0x5C proven: allocates 0x1C singleton gMenuData */
void MenuData_Create(void) {
    s32 temp_r3;

    if ((s32) gMenuData == 0) {
        temp_r3 = operator_new(0x1C, 0);
        if (temp_r3 != 0) {
            M2C_FIELD(temp_r3, s32 *, 4) = 0;
            M2C_FIELD(temp_r3, s32 *, 8) = 0;
            M2C_FIELD(temp_r3, s8 *, 0x10) = 1;
            M2C_FIELD(temp_r3, s32 *, 0) = 0;
            M2C_FIELD(temp_r3, s32 *, 0xC) = 0;
        }
        gMenuData = temp_r3;
    }
}

/* 8009D908 size 0x24 likely: clears BGM fields then state 0 to 1 | live: ran only where expected */
void MenuData_LoadWithBgm(MenuData *self) {
    self->bgmHandle = 0;
    self->bgmKind = 0;
    if ((s32) self->state == 0) {
        self->state = 1;
    }
}

/* 8009D92C size 0x38 proven: deletes gMenuData */
#define gMenuData (*(MenuData * *)&gMenuData)
#define MenuData_dtor ((void * (*)(MenuData *self, s32 arg1))MenuData_dtor)
void MenuData_Destroy(void) {
    if ((MenuData *) gMenuData != NULL) {
        MenuData_dtor(gMenuData, 1);
        gMenuData = NULL;
    }
}
#undef gMenuData
#undef MenuData_dtor

/* 8009D964 size 0x18 likely: state 0 to 1 only | live: ran only where expected */
void MenuData_Load(s32 *arg0) {
    if ((s32) *arg0 == 0) {
        *arg0 = 1;
    }
}
