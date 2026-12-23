/* game/race2/menu_strap_menu_task__80097484.c: CStrapMenuTask_OnLoad. Belongs to game/race2/menu_strap_menu_task.c, kept apart because its declarations differ from its neighbours'. */
/* 80097484 size 0x78 proven: vtable+34 */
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
    s32 unk18; /* 0x18 */
    void *menu; /* 0x1C */
    StrapFiles *files; /* 0x20 */
};
extern void *g_sceneManager;
extern void *gPadErrTask;
void StrapFiles_Update(StrapFiles *self);
s32 StrapFiles_IsReady(StrapFiles *self);
void StrapMenu_Init(void *self, StrapFiles *files);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void CPadErrTask_Create(void *task);
s32 CStrapMenuTask_OnLoad(CTask *self);

/* Loading step of the wrist strap task. When the files are ready the screen is set up, and the task that
 * watches the Wii Remotes is created. */
s32 CStrapMenuTask_OnLoad(CTask *self) {
    StrapFiles_Update(self->files);
    if (StrapFiles_IsReady(self->files) != 0) {
        StrapMenu_Init(self->menu, self->files);
        SceneManager_SetOutlineEnabled(g_sceneManager, 1);
        CPadErrTask_Create(gPadErrTask);
        self->Start();
    }
    return 0;
}
}
