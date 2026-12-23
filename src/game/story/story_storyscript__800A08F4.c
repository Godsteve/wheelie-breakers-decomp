/* game/story/story_storyscript__800A08F4.c: StoryScript_OpChrSlideInPair. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A08F4 size 0x224 tested: op 05; two characters slide in | live: own script line injected into the running talk: the picture or sound did what the name says */
#include "wb/story.h"

typedef struct CScriptChr {
    CScriptObjBase base; /* 0x00: state is 1 while it moves */
    u8 unk1C[0x20];
    u8 place;            /* 0x3C: 1 right, 2 centre, 3 left */
    u8 unk3D[0x6B];
} CScriptChr;

typedef struct ScriptChrPairCmd {
    u8 op;
    u8 unk1;
    struct {
        u8 id;
        u8 place; /* 0 right, 1 centre, 2 left */
    } chr[2]; /* 0x2 */
} ScriptChrPairCmd;

void *memcpy(void *dst, const void *src, u32 size);
StoryVec3 *CScriptObjBase_GetPos(void *self);
void CScriptObjBase_SetPos(void *self, StoryVec3 *pos);
void CScriptChr_StartMove(CScriptChr *self, StoryVec3 *from, StoryVec3 *to, u8 frames, u8 place);
f32 CScriptChr_GetMoveRatio(CScriptChr *self);
void CScriptChr_SetHighlight(CScriptChr *self, s32 mode);
void CScriptChr_SetPlace(CScriptChr *self, StoryVec3 *pos, s32 place);
s32 CScriptChr_StartAppear(CScriptChr *self);
s32 CScriptChr_IsAppearEnd(CScriptChr *self);
s32 CScriptChr_StartVanish(CScriptChr *self);
s32 CScriptChr_IsVanishEnd(CScriptChr *self);
void CScriptChr_StartIdleAnm(CScriptChr *self, f32 frame);
void CScriptChr_EndSpecialAnm(CScriptChr *self);
void CScriptTextWindow_Close(CScriptTextWindow *self, s32 fast);
void Model_SetAlpha(void *model, u8 alpha);

#pragma cplusplus on
extern "C" {
/* Story command: two characters slide in at the same time within 20 frames. The command gives a place for each:
 * 0 right, 1 centre, 2 left. */
s32 StoryScript_OpChrSlideInPair(StoryScript *self, ScriptChrPairCmd *cmd) {
    StoryVec3 from;
    StoryVec3 to;
    CScriptChr *chrs[2];
    u8 places[2];
    StoryVec3 *slot;
    CScriptChr *chr;

    chrs[0] = (CScriptChr *)self->chrs[cmd->chr[0].id];
    chrs[1] = (CScriptChr *)self->chrs[cmd->chr[1].id];
    switch (self->cmdStep) {
    case 0:
        places[0] = cmd->chr[0].place;
        places[1] = cmd->chr[1].place;
        for (s32 i = 0; i < 2; i++) {
            chr = chrs[i];
            /* The three places lie directly behind bgPos in memory. */
            slot = &(&self->bgPos)[places[i] + 1];
            switch (places[i]) {
            case 0:
                memcpy(&from, slot, sizeof(from));
                from.x += 300.0f;
                break;
            /* The centre has no start point of its own, so "from" keeps what was in it before. */
            case 1:
                break;
            case 2:
                memcpy(&from, slot, sizeof(from));
                from.x -= 300.0f;
                break;
            }
            memcpy(&to, &(&self->bgPos)[places[i] + 1], sizeof(to));
            chr->base.visible = 1;
            CScriptChr_StartMove(chr, &from, &to, 20, places[i] + 1);
            CScriptChr_SetHighlight(chr, 2);
            Model_SetAlpha(chr->base.model, 0);
        }
        CScriptTextWindow_Close(self->window, 0);
        self->cmdStep = 1;
        break;
    case 1: {
        /* Fade both in; the command is done when both stand still. */
        u8 done = 0;
        CScriptChr *chr;

        for (s32 i = 0; i < 2; i++) {
            chr = chrs[i];
            switch (chr->base.state) {
            case 0:
                done++;
                break;
            case 1:
                Model_SetAlpha(chr->base.model, (s32)(255.0f * CScriptChr_GetMoveRatio(chr)));
                break;
            }
        }
        if (done == 2) {
            return 1;
        }
        break;
    }
    }
    return 0;
}
}
#pragma cplusplus reset
