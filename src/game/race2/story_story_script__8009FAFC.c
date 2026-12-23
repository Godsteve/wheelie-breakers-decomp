/* game/race2/story_story_script__8009FAFC.c: StoryScript_Release. Belongs to game/race2/story_story_script.c, kept apart because its declarations differ from its neighbours'. */
/* 8009FAFC size 0x288 proven: frees everything Init and the script created */
#include "wb/race2.h"

#pragma cplusplus on
extern "C" {
extern void *g_sceneManager;
extern void *gSoundManager;
void __dl__FPv(void *memory);
void operator_delete_array(void *memory);
void __destroy_new_array(void *array, void (*dtor)(void *, s16));
void *ScriptReader_dtor(void *self, s16 inCharge);
void *ScriptResource_dtor(void *self, s16 inCharge);
void *CTextPaneSet_dtor(void *self, s16 inCharge);
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 alpha);
void SceneManager_SetFadeEnabled(void *self, s32 enabled);
void StoryScriptUnk88_dtor(void *self, s16 inCharge);
void SoundManager_StopAll(void *self);
/* base of characters, backgrounds and the text window */
class CScriptObj {
public:
    virtual void Init();
    virtual void Release();
    virtual void Draw();
};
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
    CScriptObj **chrs;              /* 0x2C: 22 CScriptChr pointers */
    CScriptObj **bgs;               /* 0x30 */
    CScriptObjBase *curBg[2];  /* 0x34 */
    CScriptObj **bgSolids;          /* 0x3C */
    CScriptObj *window; /* 0x40 */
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
#define SAFE_DELETE(p) if ((p) != NULL) { if ((p) != NULL) { __dl__FPv(p); } (p) = NULL; }

/* Frees the objects made by StoryScript_Init and StoryScript_Setup, switches the fade off and stops all sounds.
 * The shared text data stays. */
void StoryScript_Release(CStoryScript *self) {
    if (self->textData != NULL) {
        CTextPaneSet_dtor(self->textData, 1);
        self->textData = NULL;
    }
    if (self->reader != NULL) {
        ScriptReader_dtor(self->reader, 1);
        self->reader = NULL;
    }
    if (self->resource != NULL) {
        ScriptResource_dtor(self->resource, 1);
        self->resource = NULL;
    }
    for (s32 i = 0; i < 22; i++) {
        if (self->chrs[i] != NULL) {
            self->chrs[i]->Release();
            SAFE_DELETE(self->chrs[i]);
            self->chrs[i] = NULL;
        }
    }
    if (self->chrs != NULL) {
        operator_delete_array(self->chrs);
        self->chrs = NULL;
    }
    for (s32 i = 0; i < 14; i++) {
        if (self->bgs[i] != NULL) {
            self->bgs[i]->Release();
            SAFE_DELETE(self->bgs[i]);
            self->bgs[i] = NULL;
        }
    }
    if (self->bgs != NULL) {
        operator_delete_array(self->bgs);
        self->bgs = NULL;
    }
    for (s32 i = 0; i < 14; i++) {
        if (self->bgSolids[i] != NULL) {
            self->bgSolids[i]->Release();
            SAFE_DELETE(self->bgSolids[i]);
        }
    }
    if (self->bgSolids != NULL) {
        operator_delete_array(self->bgSolids);
        self->bgSolids = NULL;
    }
    self->window->Release();
    SAFE_DELETE(self->window);
    self->window = NULL;
    if (self->textLines != NULL) {
        __destroy_new_array(self->textLines, StoryScriptUnk88_dtor);
        self->textLines = NULL;
    }
    void *manager = g_sceneManager;
    SceneManager_SetFadeColor(manager, 0, 0, 0, 0);
    SceneManager_SetFadeEnabled(manager, 0);
    SoundManager_StopAll(gSoundManager);
}
}
#pragma cplusplus reset
