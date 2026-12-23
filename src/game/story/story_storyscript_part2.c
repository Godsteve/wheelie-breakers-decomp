/* game/story/story_storyscript_part2.c  0x800A06A4-0x800A08F4. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"


/* 800A06A4 size 0x250 tested: op 04; slides one character in, moves a present one aside | live: own script line injected into the running talk: the picture or sound did what the name says */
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

/* Story command: a character slides in from the side within 20 frames. If another one is already there, that
 * one moves to the right and the new one comes in on the left; otherwise the new one goes to the centre. */
s32 StoryScript_OpChrSlideIn(StoryScript *self, ScriptChrCmd *cmd) {
    StoryVec3 from;
    StoryVec3 to;
    StoryVec3 otherFrom;
    CScriptChr *chr;
    StoryVec3 otherTo;
    s32 i;
    CScriptChr *other;
    s32 place;

    chr = self->chrs[cmd->id];
    switch (self->cmdStep) {
    case 0:
        chr->base.visible = 1;
        other = NULL;
        /* Is another character on the screen? */
        for (i = 0; i < 22; i++) {
            if (i != cmd->id && self->chrs[i] != NULL && ((CScriptChr *)self->chrs[i])->base.visible) {
                other = self->chrs[i];
                break;
            }
        }
        if (other != NULL) {
            memcpy(&from, &self->slotLeft, sizeof(from));
            /* Start 300 units outside of the place on the left. Place 3 = left, 2 = centre, 1 = right. */
            from.x -= 300.0f;
            memcpy(&to, &self->slotLeft, sizeof(to));
            place = 3;
            memcpy(&otherFrom, CScriptObjBase_GetPos(other), sizeof(otherFrom));
            memcpy(&otherTo, &self->slotRight, sizeof(otherTo));
            CScriptChr_StartMove(other, &otherFrom, &otherTo, 20, 1);
        } else {
            memcpy(&from, &self->slotRight, sizeof(from));
            /* Alone: come in from the right and stop in the centre. */
            from.x += 300.0f;
            memcpy(&to, &self->slotCenter, sizeof(to));
            place = 2;
        }
        CScriptChr_StartMove(chr, &from, &to, 20, place);
        /* Bright, and invisible at the start. */
        CScriptChr_SetHighlight(chr, 2);
        CScriptTextWindow_Close(self->window, 0);
        Model_SetAlpha(chr->base.model, 0);
        self->cmdStep = 1;
        break;
    /* Fade in while moving; done when the character stands still. */
    case 1:
        switch (chr->base.state) {
        case 0:
            return 1;
        case 1:
            Model_SetAlpha(chr->base.model, (s32)(255.0f * CScriptChr_GetMoveRatio(chr)));
            break;
        }
        break;
    }
    return 0;
}
