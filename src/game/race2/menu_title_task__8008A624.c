/* game/race2/menu_title_task__8008A624.c: CTitleTask_OnUpdate. Belongs to game/race2/menu_title_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008A624 size 0x1E8 proven: CTitleTask vtable+44; 0x708 frames idle starts the demo */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
/* scene task base: the vtable pointer sits behind the task's list fields */
class CTask {
public:
    s32 link[4];
    virtual ~CTask();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void Start(); /* +1C */
    virtual void v20();
    virtual void v24();
    virtual void Finish(); /* +28 */
    void *next; /* 0x14 */
    s32 nextKind; /* 0x18 0 title running, 1 leave */
    void *title; /* 0x1C */
    TitleFiles *files; /* 0x20 */
    u32 bgmHandle; /* 0x24 */
    s32 frame; /* 0x28 frames without input */
    u8 timedOut; /* 0x2C replay the logo and opening */
};
extern void *gFontMgr;
extern GameData *gGameData;
extern void *gSoundManager;
extern void *g_graphics;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void CLwGraphics_SetClearColor(void *self, u8 r, u8 g, u8 b);
s32 Title_Update(void *self);
void *Title_dtor(void *self, s32 flags);
void *TitleFiles_dtor(TitleFiles *self, s32 flags);
void SoundManager_Play(void *self, u32 seId, void *owner, s32 loop, s32 playParam, f32 volume, f32 pitch);
void SoundManager_Stop(void *self, u32 *handle, s32 fadeFrames);
void MenuData_Destroy(void);
void FontMgr_ReleaseFont(void *self, s32 font);
void *operator_new(u32 size, s32 heap);
void *CKonamiLogoTask_ctor(void *self, s32 priority);
void *CLoadTask_ctor(void *self, s32 priority);
s32 CTitleTask_OnUpdate(CTask *self);

/* Main step of the title task. The A button leads to the load task; after 1800 frames without it the logos
 * start again. */
s32 CTitleTask_OnUpdate(CTask *self) {
    if (self->nextKind == 0) {
        CLwGraphics_SetClearColor(g_graphics, 0, 0, 0);
        /* A was pressed: sound, tidy up and fade the music out. */
        if (Title_Update(self->title) == 0) {
            SoundManager_Play(gSoundManager, 0x4FC, 0, 0, 0, lbl_803B2FA8, 1.0f);
            if (self->title != NULL) {
                Title_dtor(self->title, 1);
                self->title = NULL;
            }
            if (self->files != NULL) {
                TitleFiles_dtor(self->files, 1);
                self->files = NULL;
            }
            self->timedOut = 0;
            SoundManager_Stop(gSoundManager, &self->bgmHandle, 20);
            self->nextKind = 1;
        } else {
            self->frame++;
            /* 30 seconds at 60 frames per second have passed: tidy up and go back to the logos. */
            if (self->nextKind == 0 && self->frame == 1800) {
                self->timedOut = 1;
                MenuData_Destroy();
                FontMgr_ReleaseFont(gFontMgr, 1);
                FontMgr_ReleaseFont(gFontMgr, 2);
                if (self->title != NULL) {
                    Title_dtor(self->title, 1);
                    self->title = NULL;
                }
                if (self->files != NULL) {
                    TitleFiles_dtor(self->files, 1);
                    self->files = NULL;
                }
                SoundManager_Stop(gSoundManager, &self->bgmHandle, 20);
                self->nextKind = 1;
            }
        }
    /* One frame later: create the task that follows. */
    } else if (self->nextKind == 1) {
        void *task;

        if (self->timedOut) {
            task = operator_new(0x24, 0);
            if (task != NULL) {
                task = CKonamiLogoTask_ctor(task, 2);
            }
            self->next = task;
        } else {
            task = operator_new(0x18, 0);
            if (task != NULL) {
                task = CLoadTask_ctor(task, 2);
            }
            self->next = task;
            gGameData->unk7D4C = 0;
        }
        self->Finish();
    }
    return 0;
}
}
#pragma cplusplus reset
