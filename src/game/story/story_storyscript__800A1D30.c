/* game/story/story_storyscript__800A1D30.c: StoryScript_OpChrAppear. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A1D30 size 0x238 tested: op 15; places a character and plays its appear anim | live: own script line injected into the running talk: the picture or sound did what the name says */
#include "wb/story.h"

typedef struct CScriptChr {
    CScriptObjBase base; /* 0x00: state is 1 while it moves */
    u8 unk1C[0x20];
    u8 place;            /* 0x3C: 1 right, 2 centre, 3 left */
    u8 unk3D[0x6B];
} CScriptChr;

typedef struct ScriptChrCmd {
    u8 op;
    u8 unk1;
    u8 id; /* 0x2 */
} ScriptChrCmd;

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
/* Story command: a character appears at its place, with its special animation if it has one. A character
 * already there moves to the right. */
s32 StoryScript_OpChrAppear(StoryScript *self, ScriptChrCmd *cmd) {
    StoryVec3 pos;
    StoryVec3 otherFrom;
    StoryVec3 otherTo;
    CScriptChr *chr;
    CScriptChr *other;

    switch (self->cmdStep) {
    case 0:
        chr = (CScriptChr *)self->chrs[cmd->id];
        if (chr == NULL) {
            return 1;
        }
        other = NULL;
        /* Is another character on the screen? */
        for (s32 i = 0; i < 22; i++) {
            if (i != cmd->id && self->chrs[i] != NULL && ((CScriptChr *)self->chrs[i])->base.visible) {
                other = (CScriptChr *)self->chrs[i];
                break;
            }
        }
        /* Not alone: appear on the left (place 3), the other one goes to the right (1). Alone: appear in the centre (2). */
        if (other != NULL) {
            memcpy(&pos, &self->slotLeft, sizeof(pos));
            CScriptChr_SetPlace(chr, &pos, 3);
            memcpy(&otherFrom, CScriptObjBase_GetPos(other), sizeof(otherFrom));
            memcpy(&otherTo, &self->slotRight, sizeof(otherTo));
            CScriptChr_StartMove(other, &otherFrom, &otherTo, 20, 1);
        } else {
            memcpy(&pos, &self->slotCenter, sizeof(pos));
            CScriptChr_SetPlace(chr, &pos, 2);
        }
        CScriptTextWindow_Close(self->window, 0);
        chr->base.visible = 1;
        /* No special animation: only wait for the other one (step 2), or be done. */
        if (CScriptChr_StartAppear(chr) == 0) {
            if (other != NULL) {
                *(CScriptChr **)&self->cmdWork[3] = other;
                self->cmdStep = 2;
            } else {
                return 1;
            }
        } else {
            self->cmdStep = 1;
        }
        break;
    case 1:
        {
            CScriptChr *chr = (CScriptChr *)self->chrs[cmd->id];
            /* Step 1: animation over, go on with the normal one. */
            if (CScriptChr_IsAppearEnd(chr)) {
                CScriptChr_StartIdleAnm(chr, 0.0f);
                return 1;
            }
            break;
        }
    case 2:
        switch ((*(CScriptChr **)&self->cmdWork[3])->base.state) {
        case 0:
            return 1;
        }
        break;
    }
    return 0;
}
}
#pragma cplusplus reset
