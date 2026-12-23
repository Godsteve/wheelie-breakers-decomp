/* game/story/story_storyscript__800A0160.c: StoryScript_Update. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A0160 size 0x22C tested: dispatches ops through table 802692B0, updates characters, window, SE queue | live: off returning 1: the script stands still; returning 0: script ends */
#include "wb/story.h"

#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)
void *memset(void *dst, s32 value, u32 size);
#pragma cplusplus on
extern "C" {
struct ScriptCmd {
    u8 op;
    u8 length;
};

struct PadChannelData {
    u8 unk0[0x7B38];
    s32 pad; /* 0x7B38 */
};

class CStoryScript;

/* the op handlers are member functions: s32 (cmd), 1 when the op is done */
typedef s32 (CStoryScript::*ScriptOp)(ScriptCmd *cmd);

extern ScriptOp sStoryScriptOpTable[26];
extern PadChannelData *gGameData;
extern void *g_padManager;
extern void *g_sceneManager;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */

s32 ScriptReader_IsEnd(void *self);
ScriptCmd *ScriptReader_GetNext(void *self);
s32 ScriptReader_Next(void *self);
void CScriptChr_UpdateMove(void *self);
void CScriptTextWindow_Update(CScriptTextWindow *self);
void ScriptTextLine_Update(ScriptTextLine *self);
void SoundManager_Play(void *manager, s32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);
s32 Pad_IsTrig(void *pads, s32 pad, u32 button);
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 alpha);

/* StoryScript of wb/story.h, as the class whose member functions are the ops */
class CStoryScript {
public:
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

static inline void StoryScript_UpdateChrs(CStoryScript *self) {
    for (s32 i = 0; i < 22; i++) {
        if (self->chrs[i] != NULL) {
            CScriptChr_UpdateMove(self->chrs[i]);
        }
    }
}

static inline void StoryScript_UpdateLines(CStoryScript *self) {
    for (s32 i = 0; i < 2; i++) {
        ScriptTextLine_Update(&self->textLines[i]);
    }
}

/* Runs the story script for one frame. State 1 carries out the commands, state 2 fades to black. Returns 0 when
 * the script is over. */
s32 StoryScript_Update(CStoryScript *self) {
    s32 isEnd;
    ScriptSeEntry *entry;
    ScriptOp *op;
    u32 done;
    ScriptCmd *cmd;
    void *manager;

    isEnd = 0;
    switch (self->state) {
    case 1: {
        /* Carry out the current command. It is called again every frame until it returns 1. */
        isEnd = ScriptReader_IsEnd(self->reader);
        if (!isEnd) {
            cmd = ScriptReader_GetNext(self->reader);
            /* 26 commands; an empty place in the table counts as done. */
            if (cmd->op < 26) {
                op = &sStoryScriptOpTable[cmd->op];
                if (*op) {
                    done = (self->**op)(cmd);
                } else {
                    done = 1;
                }
            } else {
                done = 1;
            }
            if (done == 1) {
                /* Go on to the next command and clear the work memory for it. */
                self->cmdLength = ScriptReader_Next(self->reader);
                memset(&self->cmdStep, 0, 0x20);
            }
        /* End of the script: fade the music out. */
        } else if (self->bgmHandle != NULL) {
            SoundManager_Stop(gSoundManager, &self->bgmHandle, 10);
        }
        StoryScript_UpdateChrs(self);
        CScriptTextWindow_Update(self->window);
        StoryScript_UpdateLines(self);
        manager = gSoundManager;
        /* Up to 16 sounds can wait for their delay to run out. */
        entry = self->seQueue;
        for (s32 i = 0; i < 16; i++, entry++) {
            if (entry->active == 1 && --entry->delay <= 0) {
                entry->active = 0;
                SoundManager_Play(manager, entry->soundId, &entry->handle, 0, 0, lbl_803B2FA8, 1.0f);
            }
        }
        /* The result is not used. */
        Pad_IsTrig(g_padManager, gGameData->pad, 0x10);
        break;
    }
    case 2:
        /* Fade to black; at 255 the script is over. */
        self->fade += self->fadeStep;
        if (self->fade >= 255.0f) {
            self->fade = 255.0f;
            isEnd = 1;
        }
        SceneManager_SetFadeColor(g_sceneManager, 0, 0, 0, self->fade);
        break;
    }
    return !isEnd;
}
}
#pragma cplusplus reset
