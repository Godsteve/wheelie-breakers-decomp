/* game/menu/title_warning_logo_task__8011F17C.c: CWarningLogoTask_WaitLoad. Belongs to game/menu/title_warning_logo_task.c, kept apart because its declarations differ from its neighbours'. */
/* 8011F17C size 0x70 proven: vtable slot +34 of RTTI class CWarningLogoTask */
#include "wb/menu.h"

#pragma cplusplus on
/* CLwTask with its real virtual table; f0C.. are named by slot offset where the role is not known */
class LwTask {
public:
    s32 state;
    s32 priority;
    LwTask *next;
    LwTask *prev;
    virtual ~LwTask();             /* 0x08 */
    virtual void f0C();
    virtual void resume();         /* 0x10 */
    virtual void f14();
    virtual void f18();
    virtual void start();          /* 0x1C: loading is done, run */
    virtual void f20();
    virtual void f24();
    virtual void end();            /* 0x28 */
    virtual s32 isEnded();         /* 0x2C */
    virtual s32 init();            /* 0x30 */
    virtual s32 waitLoad();        /* 0x34 */
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual s32 exec();            /* 0x44 */
};
extern "C" {
extern void *g_sceneManager;
void CWarningLogoFile_Update(void *file);
s32 CWarningLogoFile_IsLoaded(void *file);
void CWarningLogo_Start(void *logo, void *file);
void SceneManager_SetOutlineEnabled(void *manager, s32 enabled);

class WarningLogoTask : public LwTask {
public:
    LwTask *child;
    s32 step;
    void *logo;
    void *file;
};

/* Waits for the file of the warning picture, then shows the picture and starts the task. */
s32 CWarningLogoTask_WaitLoad(WarningLogoTask *self) {
    CWarningLogoFile_Update(self->file);
    if (CWarningLogoFile_IsLoaded(self->file)) {
        CWarningLogo_Start(self->logo, self->file);
        SceneManager_SetOutlineEnabled(g_sceneManager, 0);
        self->start();
    }
    return 0;
}
}
#pragma cplusplus reset
