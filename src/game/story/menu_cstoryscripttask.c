/* game/story/menu_cstoryscripttask.c  0x800BDE78-0x800BE020. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void *CLwTask_ctor(void *self, s32 priority);
void *CLwTask_dtor(void *self, s16 flag);
s32 CStoryScriptTask_Init(CStoryScriptTask *self);
void CStoryScriptTask_ScanScriptDir(CStoryScriptTask *self);
CStoryScriptTask *CStoryScriptTask_ctor(CStoryScriptTask *self, s32 priority, s32 stage, s32 mode);
CStoryScriptTask *CStoryScriptTask_dtor(CStoryScriptTask *self, s32 flag);
extern s32 CStoryScriptTask_vtable[];
s32 DVDChangeDir(const char *dir);
void SoundManager_StopAll(void *manager);
void __dl__FPv(void *ptr);
extern void *gSoundManager;
extern char lbl_802563E4[];
int sprintf(char *buffer, const char *format, ...);
char *strcpy(void *dst, const char *src);

/* 800BDE78 size 0x7C proven: RTTI class CStoryScriptTask, vtable 8026E090; installs the vtable */
/* Constructor of the task that plays a story script. stage and mode choose the script. A line of text with both
 * numbers is put together, but it is not used. */
CStoryScriptTask *CStoryScriptTask_ctor(CStoryScriptTask *self, s32 priority, s32 stage, s32 mode) {
    char path[128];

    CLwTask_ctor(self, priority);
    self->base.vtable = CStoryScriptTask_vtable;
    self->stage = stage;
    self->mode = mode;
    sprintf(path, lbl_802563E4, stage, mode);
    return self;
}

/* 800BDEF4 size 0x78 proven: RTTI class CStoryScriptTask, vtable 8026E090; vtable slot 08 */
/* Destructor of the story script task. Sets the current folder of the disc back to the root; the memory of the
 * task is freed only when flag is above 0. */
CStoryScriptTask *CStoryScriptTask_dtor(CStoryScriptTask *self, s32 flag) {
    if (self != NULL) {
        self->base.vtable = CStoryScriptTask_vtable;
        DVDChangeDir(lbl_802563E4 + 0x14);
        CLwTask_dtor(self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

/* 800BDF6C size 0x84 proven: RTTI class CStoryScriptTask, vtable 8026E090; slot 30, state 1 */
/* First step of the story script task: changes to the script folder of the disc, lists the script files in it
 * and stops all sounds. */
s32 CStoryScriptTask_Init(CStoryScriptTask *self) {
    self->base.step = 0;
    DVDChangeDir(lbl_802563E4 + 0x16);
    /* The folder to list is the current one. */
    strcpy(self->dirName, lbl_802563E4 + 0x1E);
    self->unkCA8C = 0;
    CStoryScriptTask_ScanScriptDir(self);
    self->script = NULL;
    SoundManager_StopAll(gSoundManager);
    return 0;
}

/* 800BDFF0 size 0x30 proven: RTTI class CStoryScriptTask, vtable 8026E090; slot 34, state 2 */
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
/* Start step: tells the task system that loading is over. Always returns 0. */
extern "C" s32 CStoryScriptTask_Start(LwTask *self) {
    self->finishLoading();
    return 0;
}
#pragma cplusplus reset
