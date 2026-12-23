/* game/story/menu_cstoryscripttask_part2.c  0x800BE448-0x800BE548. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

s32 CStoryScriptTask_Main2(void);
s32 CStoryScriptTask_Main3(void);

/* 800BE448 size 0x8 proven: vtable slot 48, returns 0 */
s32 CStoryScriptTask_Main2(void) {
    return 0;
}

/* 800BE450 size 0x8 proven: vtable slot 4C, returns 0 */
s32 CStoryScriptTask_Main3(void) {
    return 0;
}

/* 800BE458 size 0x48 proven: RTTI class CStoryScriptTask, vtable 8026E090; slot 68 */
void StoryScript_Draw(void *script);

typedef struct StoryScriptTaskView {
    u8 unk0[0x18];
    s32 state;      /* 0x18 2: script is running */
    u8 unk1C[0xCA7C];
    void *script;   /* 0xCA98 */
} StoryScriptTaskView;

/* Draws the story scene. There is only something to draw while the script plays (state 2). */
s32 CStoryScriptTask_Draw(StoryScriptTaskView *self) {
    switch (self->state) {
    case 2:
        StoryScript_Draw(self->script);
        break;
    case 0:
        break;
    }
    return 0;
}

/* 800BE4A0 size 0xA8 proven: RTTI class CStoryScriptTask, vtable 8026E090; slot 70, states 7/8 */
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
extern "C" {
void *operator_new(u32 size, s32 heap);
LwTask *CStoryNextTask_ctor(LwTask *self, s32 priority);

/* Runs while the screen with the unlocked things is open. When it is dead it is deleted, the task for the next
 * stage is created and this task ends. */
s32 CStoryScriptTask_WaitChild(LwTask *self) {
    LwTask *next;

    if (self->child->isDead()) {
        if (self->child != NULL) {
            delete self->child;
            self->child = NULL;
        }
        next = (LwTask *)operator_new(0x24, 0);
        if (next != NULL) {
            next = CStoryNextTask_ctor(next, 2);
        }
        self->child = next;
        self->kill();
    }
    return 0;
}
}
#pragma cplusplus reset
