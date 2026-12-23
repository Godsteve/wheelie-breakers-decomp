/* game/story/story_storyscript__800A0DFC.c: StoryScript_OpChrSlideOutAll. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A0DFC size 0x2C0 tested: op 07; every visible character slides out | live: own script line injected into the running talk: the picture or sound did what the name says */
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
/* Story command: all characters slide out within 20 frames. Left ones leave to the left, all others to the
 * right. */
s32 StoryScript_OpChrSlideOutAll(StoryScript *self) {
    StoryVec3 from;
    StoryVec3 to;
    ScriptOpWork *work = (ScriptOpWork *)&self->cmdStep;
    CScriptChr *chr;

    switch (work->step) {
    case 0:
        /* Collect all visible characters in the work memory of the command. */
        for (s32 i = 0; i < 22; i++) {
            if (self->chrs[i] != NULL && ((CScriptChr *)self->chrs[i])->base.visible) {
                work->chrs[work->count] = (CScriptChr *)self->chrs[i];
                work->count++;
            }
        }
        for (s32 i = 0; i < work->count; i++) {
            chr = work->chrs[i];
            /* 1 = right, 2 = centre, 3 = left. */
            switch (chr->place) {
            case 1:
                memcpy(&to, &self->slotRight, sizeof(to));
                to.x += 300.0f;
                memcpy(&from, CScriptObjBase_GetPos(chr), sizeof(from));
                break;
            case 2:
                memcpy(&to, &self->slotRight, sizeof(to));
                to.x += 300.0f;
                memcpy(&from, CScriptObjBase_GetPos(chr), sizeof(from));
                break;
            case 3:
                memcpy(&to, &self->slotLeft, sizeof(to));
                to.x -= 300.0f;
                memcpy(&from, CScriptObjBase_GetPos(chr), sizeof(from));
                break;
            }
            CScriptChr_StartMove(chr, &from, &to, 20, 0);
            CScriptChr_SetHighlight(chr, 1);
        }
        CScriptTextWindow_Close(self->window, 0);
        work->step = 1;
        break;
    case 1: {
        /* Wait until everybody is out, then hide them. */
        u8 done = 0;
        for (s32 i = 0; i < work->count; i++) {
            chr = work->chrs[i];
            switch (chr->base.state) {
            case 0:
                CScriptChr_EndSpecialAnm(chr);
                chr->base.visible = 0;
                done++;
                break;
            case 1:
                /* This is a negative number (-255 to 0) and only its lowest byte is used. */
                Model_SetAlpha(chr->base.model, (s32)(255.0f * CScriptChr_GetMoveRatio(chr)) - 255);
                break;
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
