/* game/story/story_storyscript__800A1ACC.c: StoryScript_OpCrossFadeBg. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A1ACC size 0x264 tested: op 19; two backgrounds, alpha of the upper one falls | live: own script line injected into the running talk: the picture or sound did what the name says */
#include "wb/story.h"

typedef struct ScriptCrossFadeCmd {
    u8 op;
    u8 unk1;
    u8 fromId; /* 0x2 */
    u8 toId;   /* 0x3 */
} ScriptCrossFadeCmd;

#define BG(i) ((CScriptObjBase *)self->bgs[i])
#define BG_SOLID(i) ((CScriptObjBase *)self->bgSolids[i])

void Model_SetAlpha(void *model, u8 alpha);
void CScriptObjBase_SetPos(CScriptObjBase *self, StoryVec3 *pos);
void CScriptBg_RestartAnm(CScriptObjBase *self);
void CScriptBgSolid_RestartAnm(CScriptObjBase *self);

#pragma cplusplus on
extern "C" {
/* Story command: fades from one background to another. The old one lies on top and slowly becomes transparent. */
s32 StoryScript_OpCrossFadeBg(StoryScript *self, ScriptCrossFadeCmd *cmd) {

    switch (self->cmdStep) {
    case 0: {
        u8 hasFrom = 0;
        u8 hasTo = 0;
        s32 from = 0;
        s32 to = 0;

        /* Hide all backgrounds and find the two that are needed. */
        for (s32 i = 0; i < 14; i++) {
            if (BG(i) != NULL) {
                BG(i)->visible = 0;
                Model_SetAlpha(BG(i)->model, 255);
                if (i == cmd->fromId) {
                    StoryVec3 pos;

                    BG(i)->visible = 1;
                    pos = self->bgPos;
                    /* The old one goes 1 unit in front of the new one. */
                    pos.y += 1.0f;
                    CScriptObjBase_SetPos(BG(i), &pos);
                    self->curBg[1] = BG(i);
                    CScriptBg_RestartAnm(self->curBg[1]);
                    from = i;
                    hasFrom = 1;
                } else if (i == cmd->toId) {
                    BG(i)->visible = 1;
                    CScriptObjBase_SetPos(BG(i), &self->bgPos);
                    self->curBg[0] = BG(i);
                    CScriptBg_RestartAnm(self->curBg[0]);
                    hasTo = 1;
                    to = i;
                }
            }
        }
        /* Work value: how visible the old background still is. */
        *(s16 *)&self->cmdWork[1] = 255;
        if (hasFrom == 1 && hasTo == 1) {
            self->cmdStep = 1;
            /* Coming from background 13, the hologram version of the new background is used. */
            if (from == 13 && BG_SOLID(to) != NULL) {
                BG(to)->visible = 0;
                BG_SOLID(to)->visible = 1;
                self->curBg[0] = BG_SOLID(to);
                CScriptObjBase_SetPos(self->curBg[0], &self->bgPos);
            }
            return 0;
        }
        break;
    }
    case 1:
        for (s32 i = 0; i < 2; i++) {
            switch (i) {
            case 0:
                break;
            case 1:
                /* 2 steps per frame, so the fade takes about 128 frames. */
                *(s16 *)&self->cmdWork[1] -= 2;
                if (*(s16 *)&self->cmdWork[1] <= 0) {
                    self->curBg[i]->visible = 0;
                    /* This byte marks a hologram background: start its animations. */
                    if (self->curBg[0]->unk1B != 0) {
                        CScriptBgSolid_RestartAnm(self->curBg[0]);
                    }
                    return 1;
                }
                Model_SetAlpha(self->curBg[i]->model, *(s16 *)&self->cmdWork[1]);
                return 0;
            }
        }
        break;
    }
    return 1;
}
}
#pragma cplusplus reset
