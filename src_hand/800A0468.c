extern void *g_sceneManager;
typedef struct ScriptFadeCmd {
    u8 op;
    u8 unk1;
    u8 frames; /* 0x2 */
} ScriptFadeCmd;
void SceneManager_SetFadeColor(void *self, u8 r, u8 g, u8 b, u8 alpha);

/* cmdWork[0] = alpha, cmdWork[1] = frame */
s32 StoryScript_OpFadeOut(StoryScript *self, ScriptFadeCmd *cmd) {
    void *scene = g_sceneManager;

    switch (self->cmdStep) {
    case 0:
        self->cmdWork[0] = 0;
        SceneManager_SetFadeColor(scene, 0, 0, 0, 0);
        self->cmdWork[1] = 0;
        self->cmdStep = 1;
        break;
    case 1:
        self->cmdWork[1]++;
        if (self->cmdWork[1] >= cmd->frames) {
            self->cmdWork[1] = cmd->frames;
        }
        self->cmdWork[0] = 255.0 * ((f32)self->cmdWork[1] / (f32)cmd->frames);
        SceneManager_SetFadeColor(scene, 0, 0, 0, self->cmdWork[0]);
        if (self->cmdWork[0] >= 255) {
            return 1;
        }
        break;
    }
    return 0;
}
