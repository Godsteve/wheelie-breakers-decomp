/* game/race2/story_story_script__8009F900.c: StoryScript_Init. Belongs to game/race2/story_story_script.c, kept apart because its declarations differ from its neighbours'. */
/* 8009F900 size 0x1BC proven: script reader, files, tables for 22 characters and 14 backgrounds */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
extern void *g_sceneManager;
extern void *gSoundManager;
void *memset(void *dst, s32 value, u32 size);
void *operator_new(u32 size, s32 heap);
void *operator_new_array(u32 size, s32 heap);
void *__construct_new_array(void *memory, void (*ctor)(void *), void (*dtor)(void *, s16), u32 size, u32 count);
void *ScriptReader_ctor(void *self);
void ScriptReader_Load(void *self, s32 scriptNo);
void *ScriptResource_ctor(void *self);
void ScriptResource_LoadCommon(void *self);
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 alpha);
void SceneManager_SetFadeEnabled(void *self, s32 enabled);
s32 TextData_Create(void);
void StoryScriptUnk88_dtor(void *self, s16 inCharge);
s32 ScriptTextLine_Clear(void *self);
void SoundManager_LoadGroup(void *self, s32 group);
void LayoutText_CreateInstance(void);
struct StoryVec3 { f32 x, y, z; };
struct ScriptSeEntry { u8 unk0[0x10]; };
struct ScriptTextLine { u8 unk0[0x24]; };
struct CScriptObjBase;
struct CScriptTextWindow;
struct ScriptResource;
struct CStoryScript {
    u8 state;                  /* 0x00: 1 runs ops, 2 fades out */
    u8 cmdStep;                /* 0x01: step of the running op, start of 0x20 work bytes */
    u8 cmdWork[0x1F];          /* 0x02 */
    u8 cmdLength;              /* 0x21 */
    u8 unk22[0x2];
    f32 fade;                  /* 0x24 */
    f32 fadeStep;              /* 0x28 */
    void **chrs;               /* 0x2C: 22 CScriptChr pointers */
    void **bgs;                /* 0x30 */
    CScriptObjBase *curBg[2];  /* 0x34 */
    void **bgSolids;           /* 0x3C */
    CScriptTextWindow *window; /* 0x40 */
    void *reader;              /* 0x44 */
    ScriptResource *resource;  /* 0x48 */
    StoryVec3 bgPos;           /* 0x4C */
    StoryVec3 slotRight;       /* 0x58 */
    StoryVec3 slotCenter;      /* 0x64 */
    StoryVec3 slotLeft;        /* 0x70 */
    StoryVec3 bgInitPos;       /* 0x7C */
    ScriptTextLine *textLines; /* 0x88: two lines */
    void *textData;            /* 0x8C */
    void *bgmHandle;           /* 0x90 */
    ScriptSeEntry seQueue[16]; /* 0x94 */
};

/* Starts loading a story script and its common files. */
s32 StoryScript_Init(CStoryScript *self, s32 scriptNo) {
    self->reader = NULL;
    void *reader = operator_new(0x18, 1);
    if (reader != NULL) {
        reader = ScriptReader_ctor(reader);
    }
    self->reader = reader;
    ScriptReader_Load(self->reader, scriptNo);
    void *resource = operator_new(0xFC, 1);
    if (resource != NULL) {
        resource = ScriptResource_ctor(resource);
    }
    self->resource = (ScriptResource *)resource;
    ScriptResource_LoadCommon(self->resource);
    self->cmdLength = 0;
    memset(&self->cmdStep, 0, 0x20);
    self->chrs = NULL;
    self->chrs = (void **)operator_new_array(22 * sizeof(void *), 1);
    memset(self->chrs, 0, 22 * sizeof(void *));
    self->bgs = NULL;
    self->bgs = (void **)operator_new_array(14 * sizeof(void *), 1);
    memset(self->bgs, 0, 14 * sizeof(void *));
    memset(self->curBg, 0, sizeof(self->curBg));
    self->bgSolids = NULL;
    self->bgSolids = (void **)operator_new_array(14 * sizeof(void *), 1);
    memset(self->bgSolids, 0, 14 * sizeof(void *));
    self->window = NULL;
    void *manager = g_sceneManager;
    SceneManager_SetFadeColor(manager, 0, 0, 0, 255);
    SceneManager_SetFadeEnabled(manager, 1);
    TextData_Create();
    self->textLines = (ScriptTextLine *)__construct_new_array(operator_new_array(2 * 0x24 + 0x10, 1), NULL, StoryScriptUnk88_dtor, 0x24, 2);
    for (s32 i = 0; i < 2; i++) {
        ScriptTextLine_Clear(&self->textLines[i]);
    }
    SoundManager_LoadGroup(gSoundManager, 0);
    LayoutText_CreateInstance();
    self->textData = NULL;
    self->bgmHandle = NULL;
    memset(self->seQueue, 0, sizeof(self->seQueue));
    return 1;
}
}
#pragma cplusplus reset
