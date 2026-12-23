/* game/race2/menu_title_task__8008A4F4.c: CTitleTask_OnLoad. Belongs to game/race2/menu_title_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8008A4F4 size 0x130 proven: CTitleTask vtable+34 */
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
    s32 nextKind; /* 0x18 */
    void *title; /* 0x1C */
    TitleFiles *files; /* 0x20 */
    u32 bgmHandle; /* 0x24 */
    s32 unk28; /* 0x28 */
};
extern void *gSoundManager;
extern void *g_sceneManager;
extern TextData *gTextData;
extern const f32 lbl_803B2FA8; /* default volume, 1.0 */
void TitleFiles_Update(TitleFiles *self);
s32 TitleFiles_IsReady(TitleFiles *self);
s32 TextData_IsReady(TextData *self);
s32 SoundManager_GetStatus(void *self, u32 *handle);
void SoundManager_Prepare(void *self, s32 seId, u32 *handle, s32 loop, s32 playParam);
void SoundManager_StartPrepared(void *self, u32 *handle, f32 volume, f32 pitch);
void SoundManager_SetCategoryVolume(void *self, s32 category, s32 frames, f32 volume);
void Title_Init(void *self, TitleFiles *files);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
s32 CTitleTask_OnLoad(CTask *self);

/* Loading step of the title task: waits for the files, the texts and the title music, then starts the title
 * screen. */
s32 CTitleTask_OnLoad(CTask *self) {
    TitleFiles_Update(self->files);
    if (TitleFiles_IsReady(self->files) != 0 && TextData_IsReady(gTextData) != 0) {
        s32 status = SoundManager_GetStatus(gSoundManager, &self->bgmHandle);
        /* Music not requested yet: prepare sound 1. */
        if (status == 0) {
            SoundManager_Prepare(gSoundManager, 1, &self->bgmHandle, 0, 0);
        }
        /* Music ready. */
        if (status == 2) {
            f32 volume;
            Title_Init(self->title, self->files);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            SoundManager_StartPrepared(gSoundManager, &self->bgmHandle, lbl_803B2FA8, 1.0f);
            /* Default volume of 80% for the sound kinds 3, 4 and 5. */
            volume = 0.8f;
            SoundManager_SetCategoryVolume(gSoundManager, 3, 0, volume);
            SoundManager_SetCategoryVolume(gSoundManager, 4, 0, volume);
            SoundManager_SetCategoryVolume(gSoundManager, 5, 0, volume);
            self->unk28 = 0;
            self->Start();
            self->nextKind = 0;
        }
    }
    return 0;
}
}
