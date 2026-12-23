/* game/story/story_storyscript__800A0584.c: StoryScript_OpFadeIn. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A0584 size 0x120 tested: op 03; fade alpha falls | live: own script line injected into the running talk: the picture or sound did what the name says */
#include "wb/story.h"

extern void *g_sceneManager;
typedef struct ScriptFadeCmd {
    u8 op;
    u8 unk1;
    u8 frames; /* 0x2 */
} ScriptFadeCmd;
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 alpha);

/* cmdWork[0] = alpha, cmdWork[1] = frames left */
s32 StoryScript_OpFadeIn(StoryScript *self, ScriptFadeCmd *cmd) {
    void *scene = g_sceneManager;

    switch (self->cmdStep) {
    case 0:
        self->cmdWork[0] = 255;
        SceneManager_SetFadeColor(scene, 0, 0, 0, 255);
        self->cmdWork[1] = cmd->frames;
        self->cmdStep = 1;
        break;
    case 1:
        self->cmdWork[1]--;
        if (self->cmdWork[1] <= 0) {
            self->cmdWork[1] = 0;
        }
        self->cmdWork[0] = 255.0 * ((f32)self->cmdWork[1] / (f32)cmd->frames);
        SceneManager_SetFadeColor(scene, 0, 0, 0, self->cmdWork[0]);
        if (self->cmdWork[0] == 0) {
            return 1;
        }
        break;
    }
    return 0;
}
