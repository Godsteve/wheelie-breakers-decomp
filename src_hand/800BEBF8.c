#pragma cplusplus on
#ifndef LWTASK_CLASS
#define LWTASK_CLASS
class LwTask {
public:
    s32 state;    /* 0x00 */
    s32 priority; /* 0x04 */
    LwTask *next; /* 0x08 */
    LwTask *prev; /* 0x0C */
    virtual ~LwTask();            /* 0x08 */
    virtual s32 getState();       /* 0x0C */
    virtual void requestRun();    /* 0x10 */
    virtual void requestState7(); /* 0x14 */
    virtual void requestState8(); /* 0x18 */
    virtual void finishLoading(); /* 0x1C */
    virtual void sleep();         /* 0x20 */
    virtual void wake();          /* 0x24 */
    virtual void kill();          /* 0x28 */
    virtual s32 isDead();         /* 0x2C */
    LwTask *child; /* 0x14: task that is waited for */
    s32 step;      /* 0x18 */
};
#endif
#ifndef STORYTITLETASK_CLASS
#define STORYTITLETASK_CLASS
class StoryTitleTask : public LwTask {
public:
    void *ctrl;     /* 0x1C */
    void *menuBase; /* 0x20 */
};
#endif
extern "C" {
extern void *gFontMgr;
extern void *gGameData;
extern void *gTextData;
extern void *g_sceneManager;
void MenuData_Update(void *self);
s32 MenuData_IsReady(void *self);
void MenuData_StopBgm(void *self);
s32 TextData_IsReady(void *self);
s32 FontMgr_IsFontLoaded(void *self, s32 font);
void StoryTitleCtrl_Setup(void *self, void *menuBase);
s32 StoryTitleCtrl_Update(void *self);
void StoryTitleCtrl_dtor(void *self, s32 flag);
void SceneManager_SetOutlineEnabled(void *self, s32 enabled);
void *GameData_GetActiveSlot(void *self);
void *operator_new(u32 size, s32 heap);
void *CStoryScriptTask_ctor(void *self, s32 priority, s32 stage, s32 mode);

/* Main step of the stage title task. Step 0 waits for the files; step 1 shows the title and then starts part 1
 * of the story script of this stage. */
s32 CStoryTitleTask_Main(StoryTitleTask *self) {
    void *slot;
    void *script;

    /* Wait until menu files, texts and both fonts are there. */
    if (self->step == 0) {
        MenuData_Update(self->menuBase);
        if (MenuData_IsReady(self->menuBase) && TextData_IsReady(gTextData) && FontMgr_IsFontLoaded(gFontMgr, 1) && FontMgr_IsFontLoaded(gFontMgr, 2)) {
            StoryTitleCtrl_Setup(self->ctrl, self->menuBase);
            SceneManager_SetOutlineEnabled(g_sceneManager, 1);
            MenuData_StopBgm(self->menuBase);
            self->step = 1;
        }
    } else if (self->step == 1) {
        if (StoryTitleCtrl_Update(self->ctrl) == 0) {
            self->kill();
            slot = GameData_GetActiveSlot(gGameData);
            script = operator_new(sizeof(CStoryScriptTask), 0);
            if (script != NULL) {
                /* The halfword at +98A of the save slot is the stage. */
                script = CStoryScriptTask_ctor(script, 2, M2C_FIELD(slot, s16 *, 0x98A), 1);
            }
            self->child = (LwTask *)script;
            if (self->child != NULL) {
                if (self->ctrl != NULL) {
                    StoryTitleCtrl_dtor(self->ctrl, 1);
                    self->ctrl = NULL;
                }
                self->kill();
            }
        }
    }
    return 0;
}
}
#pragma cplusplus reset
