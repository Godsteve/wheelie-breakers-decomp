/* game/story/story_storyscript_part3.c  0x800A1508-0x800A17B8. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"


/* 800A1508 size 0xF8 tested: op 0B; makes one background visible | live: own script line injected into the running talk: the picture or sound did what the name says */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
/* story command with the number of a background */
typedef struct ScriptBgCmd {
    u8 op;
    u8 unk1;
    u8 id; /* 0x2 */
} ScriptBgCmd;
void *memset(void *dst, s32 value, u32 size);
void Model_SetAlpha(void *model, s32 alpha);
void CScriptObjBase_SetPos(CScriptObjBase *self, StoryVec3 *pos);

#pragma cplusplus on
#pragma dont_inline off
#pragma always_inline on
#pragma inline_depth(8)

extern "C" {
/* Story command 0x0B: shows one of the 14 backgrounds and hides all others, the hologram versions (bgSolids)
 * too. Always returns 1.
 * Not finished: the command and the loop counter are in each other's registers (r30 and r29). */
s32 StoryScript_OpShowBg(StoryScript *self, ScriptBgCmd *cmd) {
    /* A wrong number is ignored. */
    if (cmd->id >= 14) {
        return 1;
    }
    memset(self->curBg, 0, sizeof(self->curBg));
    for (s32 i = 0; i < 14; i++) {
        /* Hide it and make it solid again (alpha 255), in case it was faded. */
        if (((CScriptObjBase *)self->bgs[i]) != NULL) {
            ((CScriptObjBase *)self->bgs[i])->visible = 0;
            Model_SetAlpha(((CScriptObjBase *)self->bgs[i])->model, 255);
            /* The wanted one is put in its place, shown and remembered. */
            if (i == cmd->id) {
                CScriptObjBase_SetPos(((CScriptObjBase *)self->bgs[i]), &self->bgPos);
                ((CScriptObjBase *)self->bgs[i])->visible = 1;
                self->curBg[0] = (CScriptObjBase *)self->bgs[i];
            }
        }
        /* The hologram version stays hidden. */
        if (((CScriptObjBase *)self->bgSolids[i]) != NULL) {
            ((CScriptObjBase *)self->bgSolids[i])->visible = 0;
            Model_SetAlpha(((CScriptObjBase *)self->bgSolids[i])->model, 255);
        }
    }
    return 1;
}
}
#pragma cplusplus reset
#endif

/* 800A1600 size 0x134 tested: op 0C; hides all, shows the solid variant or the normal one | live: own script line injected into the running talk: the picture or sound did what the name says */
#if 0 /* draft, nearly the same, see docs/PATTERNS.md */
/* story command with the number of a background */
typedef struct ScriptBgCmd {
    u8 op;
    u8 unk1;
    u8 id; /* 0x2 */
} ScriptBgCmd;
void *memset(void *dst, s32 value, u32 size);
void Model_SetAlpha(void *model, s32 alpha);
void CScriptObjBase_SetPos(void *self, StoryVec3 *pos);
#pragma cplusplus on
extern "C" {
/* Story command 0x0C: shows the hologram version (Solid Vision, bgSolids) of a background, or the normal one if
 * there is no such version. All others are hidden. Always returns 1.
 * Not finished: the command and the loop counter are in each other's registers (r30 and r29). */
s32 StoryScript_OpShowBgSolid(StoryScript *self, ScriptBgCmd *cmd) {
    /* A wrong number is ignored. */
    if (cmd->id >= 14) {
        return 1;
    }
    memset(self->curBg, 0, sizeof(self->curBg));
    for (s32 i = 0; i < 14; i++) {
        /* Hide both versions and make them solid again (alpha 255), in case they were faded. */
        if (((CScriptObjBase *)self->bgs[i]) != NULL) {
            ((CScriptObjBase *)self->bgs[i])->visible = 0;
            Model_SetAlpha(((CScriptObjBase *)self->bgs[i])->model, 255);
        }
        if (((CScriptObjBase *)self->bgSolids[i]) != NULL) {
            ((CScriptObjBase *)self->bgSolids[i])->visible = 0;
            Model_SetAlpha(((CScriptObjBase *)self->bgSolids[i])->model, 255);
        }
        /* The wanted one is put in its place, shown and remembered. */
        if (i == cmd->id) {
            if (((CScriptObjBase *)self->bgSolids[i]) != NULL) {
                CScriptObjBase_SetPos(((CScriptObjBase *)self->bgSolids[i]), &self->bgPos);
                ((CScriptObjBase *)self->bgSolids[i])->visible = 1;
                self->curBg[0] = ((CScriptObjBase *)self->bgSolids[i]);
            } else if (((CScriptObjBase *)self->bgs[i]) != NULL) {
                CScriptObjBase_SetPos(((CScriptObjBase *)self->bgs[i]), &self->bgPos);
                ((CScriptObjBase *)self->bgs[i])->visible = 1;
                self->curBg[0] = ((CScriptObjBase *)self->bgs[i]);
            }
        }
    }
    return 1;
}
}
#pragma cplusplus reset
#endif

/* 800A1734 size 0x84 tested: op 13; text to line object 0 | live: own script line injected into the running talk: the picture or sound did what the name says */
extern char lbl_80254430[];
typedef struct ScriptTextCmd {
    u8 op;
    u8 unk1[3];
    s32 args[3]; /* 0x4 */
} ScriptTextCmd;

void *CTextPaneSet_FindPane(void *textData, const char *name);
void ScriptTextLine_Set(ScriptTextLine *line, void *pane, s32 text, s32 textSub, s32 textNo, s32 r, s32 g, s32 b, f32 width, s32 alpha, s32 typing);

/* Story command: sets the first extra text line, in black, 640 wide. The three arguments are the numbers of the
 * text. */
s32 StoryScript_OpSetText0(StoryScript *self, ScriptTextCmd *cmd) {
    ScriptTextLine_Set(&self->textLines[0], CTextPaneSet_FindPane(self->textData, lbl_80254430 + 0x13), cmd->args[0], cmd->args[1],
                       cmd->args[2], 0, 0, 0, 640.0f, 255, 0);
    return 1;
}
