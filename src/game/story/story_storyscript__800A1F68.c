/* game/story/story_storyscript__800A1F68.c: StoryScript_OpChrAppearPair. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A1F68 size 0x188 tested: op 16; same for two characters | live: own script line injected into the running talk: the picture or sound did what the name says */
#include "wb/story.h"

typedef struct CScriptChr {
    CScriptObjBase base; /* 0x00: state is 1 while it moves */
    u8 unk1C[0x20];
    u8 place;            /* 0x3C: 1 right, 2 centre, 3 left */
    u8 unk3D[0x6B];
} CScriptChr;

typedef struct ScriptChrIdsCmd {
    u8 op;
    u8 unk1;
    u8 id[2]; /* 0x2 */
} ScriptChrIdsCmd;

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

/* step and work bytes of the running op, 0x1 in StoryScript */
typedef struct ScriptAppearWork {
    u8 step;       /* 0x0 */
    u8 unk1[0x3];
    u8 playing[2]; /* 0x4 */
} ScriptAppearWork;

#pragma cplusplus on
extern "C" {
/* Story command: two characters appear at the same time, the first on the left and the second on the right. */
s32 StoryScript_OpChrAppearPair(StoryScript *self, ScriptChrIdsCmd *cmd) {
    StoryVec3 pos;
    CScriptChr *chrs[2];
    ScriptAppearWork *work = (ScriptAppearWork *)&self->cmdStep;
    CScriptChr *chr;

    chrs[0] = (CScriptChr *)self->chrs[cmd->id[0]];
    chrs[1] = (CScriptChr *)self->chrs[cmd->id[1]];
    switch (work->step) {
    case 0: {
        /* 3 = left, 1 = right. */
        u8 places[2] = {3, 1};

        for (s32 i = 0; i < 2; i++) {
            chr = chrs[i];
            memcpy(&pos, &(&self->bgPos)[places[i]], sizeof(pos));
            CScriptChr_SetPlace(chr, &pos, places[i]);
            chr->base.visible = 1;
            work->playing[i] = 1;
            /* No special animation: nothing to wait for. */
            if (CScriptChr_StartAppear(chr) == 0) {
                work->playing[i] = 0;
            }
        }
        CScriptTextWindow_Close(self->window, 0);
        work->step = 1;
        break;
    }
    case 1: {
        /* Wait until both animations are over. */
        u8 done = 0;
        CScriptChr *chr;

        for (s32 i = 0; i < 2; i++) {
            if (work->playing[i] == 1) {
                chr = chrs[i];
                if (CScriptChr_IsAppearEnd(chr)) {
                    CScriptChr_StartIdleAnm(chr, 0.0f);
                    done++;
                }
            } else {
                done++;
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
