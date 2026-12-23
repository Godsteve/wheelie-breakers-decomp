/* game/story/story_storyscript__800A20F0.c: StoryScript_OpChrDisappear. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A20F0 size 0x4EC tested: op 17; appear anim backwards or a slide, then hides | live: own script line injected into the running talk: the picture or sound did what the name says */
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

/* step and work bytes of the running op, 0x1 in StoryScript */
typedef struct ScriptOpWork {
    u8 step;             /* 0x0 */
    u8 count;            /* 0x1 */
    u8 unk2[0x2];
    CScriptChr *chrs[7]; /* 0x4 */
} ScriptOpWork;

/* Story command: a character disappears, either with its special animation or by sliding out. If another one is
 * there, it then moves to the centre. */
s32 StoryScript_OpChrDisappear(StoryScript *self, ScriptChrCmd *cmd) {
    CScriptChr *other;
    CScriptChr *chr;
    s32 i;

    chr = self->chrs[cmd->id];
    switch (self->cmdStep) {
    case 0:
        chr->base.visible = 1;
        /* No special animation: slide out to the side, just like in StoryScript_OpChrSlideOut. */
        if (CScriptChr_StartVanish(chr) == 0) {
            StoryVec3 from;
            StoryVec3 to;
            StoryVec3 otherFrom;
            StoryVec3 otherTo;
            s32 place;

            other = NULL;
            for (i = 0; i < 22; i++) {
                if (i != cmd->id && self->chrs[i] != NULL && ((CScriptChr *)self->chrs[i])->base.visible) {
                    other = self->chrs[i];
                    break;
                }
            }
            if (other != NULL) {
                /* Leave to the nearer side: 1 = right, 3 = left. */
                switch (chr->place) {
                case 1:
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
                place = chr->place;
                memcpy(&otherFrom, CScriptObjBase_GetPos(other), sizeof(otherFrom));
                memcpy(&otherTo, &self->slotCenter, sizeof(otherTo));
                CScriptChr_StartMove(other, &otherFrom, &otherTo, 20, 2);
                CScriptChr_SetHighlight(other, 2);
            } else {
                memcpy(&to, &self->slotRight, sizeof(to));
                to.x += 300.0f;
                memcpy(&from, CScriptObjBase_GetPos(chr), sizeof(from));
                place = 1;
            }
            CScriptChr_StartMove(chr, &from, &to, 20, place);
            CScriptChr_SetHighlight(chr, 1);
            Model_SetAlpha(chr->base.model, 255);
            self->cmdStep = 1;
        } else {
            /* Special animation started: wait for its end in step 2. */
            self->cmdStep = 2;
        }
        CScriptTextWindow_Close(self->window, 0);
        break;
    case 1:
        switch (chr->base.state) {
        case 0:
            /* Step 1 is over: hide the character. */
            CScriptChr_EndSpecialAnm(chr);
            chr->base.visible = 0;
            return 1;
        case 1:
            /* This is a negative number (-255 to 0) and only its lowest byte is used. */
            Model_SetAlpha(chr->base.model, (s32)(255.0f * CScriptChr_GetMoveRatio(chr)) - 255);
            break;
        }
        break;
    case 2:
        /* Step 2: animation over. Move the other character to the centre, if there is one. */
        if (CScriptChr_IsVanishEnd(chr)) {
            chr->base.visible = 0;
            other = NULL;
            for (i = 0; i < 22; i++) {
                if (i != cmd->id && self->chrs[i] != NULL && ((CScriptChr *)self->chrs[i])->base.visible) {
                    other = self->chrs[i];
                    break;
                }
            }
            if (other != NULL) {
                StoryVec3 from;
                StoryVec3 to;
                StoryVec3 otherFrom;
                StoryVec3 otherTo;

                switch (chr->place) {
                case 1:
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
                memcpy(&otherFrom, CScriptObjBase_GetPos(other), sizeof(otherFrom));
                memcpy(&otherTo, &self->slotCenter, sizeof(otherTo));
                CScriptChr_StartMove(other, &otherFrom, &otherTo, 20, 2);
                CScriptChr_SetHighlight(other, 2);
                *(CScriptChr **)&self->cmdWork[3] = other;
                self->cmdStep = 3;
            } else {
                return 1;
            }
        }
        break;
    case 3:
        /* Step 3: wait until the other character stands still. */
        switch ((*(CScriptChr **)&self->cmdWork[3])->base.state) {
        case 0:
            chr->base.visible = 0;
            return 1;
        }
        break;
    }
    return 0;
}
