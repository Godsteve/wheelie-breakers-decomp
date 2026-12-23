/* game/story/story_storyscript__800A1324.c: StoryScript_OpSay. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A1324 size 0x1E4 tested: op 12; speaker focus, mouth/face, text and name to the window, waits for A | live: own script line injected into the running talk: the picture or sound did what the name says */
#include "wb/story.h"

extern char lbl_80254430[];
extern void *g_padManager;
extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */
typedef struct ScriptSayGameData {
    u8 unk0[0x7B38];
    s32 pad; /* 0x7B38 */
} ScriptSayGameData;
extern ScriptSayGameData *gGameData;

typedef struct ScriptSayCmd {
    u8 op;
    u8 unk1[3];
    s32 args[3]; /* 0x4 */
    u8 chr;      /* 0x10: 21 has no picture */
    u8 face;     /* 0x11 */
} ScriptSayCmd;

void *CTextPaneSet_FindPane(void *textData, const char *name);
void CScriptTextWindow_AddText(CScriptTextWindow *self, void *pane, void *textGroup, s32 textSub, s32 text, u8 r, u8 g, u8 b, u8 typing);
void CScriptChr_SetHighlight(void *self, s32 mode);
void CScriptChr_SetFace(void *self, s32 face);
void SoundManager_Play(void *manager, s32 soundId, void **handle, s32 speaker, s32 fadeFrames, f32 volume, f32 pitch);
s32 Pad_IsTrig(void *pads, s32 pad, u32 button);

/* Story command: a character says a text. The window shows the text and the name of the speaker; the A button
 * goes on. */
s32 StoryScript_OpSay(StoryScript *self, ScriptSayCmd *cmd) {
    s32 i;

    switch (self->cmdStep) {
    case 0: {
        /* The speaker is bright (2), all others dark (1). */
        for (i = 0; i < 22; i++) {
            if (self->chrs[i] != NULL) {
                if (i != cmd->chr) {
                    CScriptChr_SetHighlight(self->chrs[i], 1);
                } else {
                    CScriptChr_SetHighlight(self->chrs[i], 2);
                }
            }
        }
        /* Character 21 gets no face. */
        if (cmd->chr != 21) {
            CScriptChr_SetFace(self->chrs[cmd->chr], cmd->face);
        }
        /* The three arguments are the numbers of the text; white letters. */
        CScriptTextWindow_AddText(self->window, CTextPaneSet_FindPane(self->textData, lbl_80254430 + 0x13), cmd->args[0], cmd->args[1],
                                  cmd->args[2], 255, 255, 255, 0);
        {
            /* text ids of the speaker names */
            const s32 names[22] = {
                100, 101, 102, 106, 107, 6000, 6001, 6002, 111, 6003, 6004,
                103, 108, 109, 104, 105, 110, 6005, 6006, 114, 6007, 6008,
            };

            CScriptTextWindow_AddText(self->window, CTextPaneSet_FindPane(self->textData, lbl_80254430 + 0x1F), 1, 0,
                                      names[cmd->chr], 255, 255, 255, 0);
        }
        self->cmdStep = 1;
        break;
    }
    case 1:
        /* Text finished: wait for A (0x800). */
        if (self->window->base.state == 0 && Pad_IsTrig(g_padManager, gGameData->pad, 0x800)) {
            SoundManager_Play(gSoundManager, 0x4DF, NULL, 0, 0, lbl_803B2FA8, 1.0f);
            return 1;
        }
        break;
    }
    return 0;
}
