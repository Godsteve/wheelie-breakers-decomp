/* game/story/story_storyscript__800A25DC.c: StoryScript_OpChrVanishAll. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A25DC size 0x184 tested: op 18; removes every visible character | live: own script line injected into the running talk: the picture or sound did what the name says */
#include "wb/story.h"

typedef struct CScriptChr {
    CScriptObjBase base; /* 0x00: state is 1 while it moves */
    u8 unk1C[0x20];
    u8 place;            /* 0x3C: 1 right, 2 centre, 3 left */
    u8 unk3D[0x6B];
} CScriptChr;

/* step and work bytes of the running op, 0x1 in StoryScript */
typedef struct ScriptOpWork {
    u8 step;             /* 0x0 */
    u8 count;            /* 0x1 */
    u8 unk2[0x2];
    CScriptChr *chrs[7]; /* 0x4 */
} ScriptOpWork;

StoryVec3 *CScriptObjBase_GetPos(void *self);
s32 CScriptChr_StartVanish(CScriptChr *self);
s32 CScriptChr_IsVanishEnd(CScriptChr *self);
void CScriptTextWindow_Close(CScriptTextWindow *self, s32 fast);

#pragma cplusplus on
extern "C" {
/* Story command: up to two visible characters vanish with their special animation. A character without one
 * never counts as finished, so the command would then not end. */
s32 StoryScript_OpChrVanishAll(StoryScript *self) {
    ScriptOpWork *work = (ScriptOpWork *)&self->cmdStep;
    CScriptChr *chr;

    switch (work->step) {
    case 0:
        for (s32 i = 0; i < 22; i++) {
            chr = (CScriptChr *)self->chrs[i];
            if (chr != NULL && chr->base.visible && work->count < 2) {
                work->chrs[work->count] = chr;
                work->count++;
            }
        }
        for (s32 i = 0; i < work->count; i++) {
            CScriptChr_StartVanish(work->chrs[i]);
        }
        CScriptTextWindow_Close(self->window, 0);
        work->step = 1;
        break;
    case 1: {
        u8 done = 0;
        CScriptChr *chr;

        for (s32 i = 0; i < work->count; i++) {
            chr = work->chrs[i];
            if (CScriptChr_IsVanishEnd(chr)) {
                chr->base.visible = 0;
                done++;
            }
        }
        if (done == work->count) {
            return 1;
        }
        break;
    }
    }
    return 0;
}
}
#pragma cplusplus reset
