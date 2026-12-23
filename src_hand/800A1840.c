typedef struct ScriptWaitCmd {
    u8 op;
    u8 unk1;
    u8 frames; /* 0x2 */
} ScriptWaitCmd;

/* Story command: waits for a number of frames. */
s32 StoryScript_OpWaitFrames(StoryScript *self, ScriptWaitCmd *cmd) {
    switch (self->cmdStep) {
    case 0:
        self->cmdWork[0] = cmd->frames;
        self->cmdStep = 1;
        /* fallthrough */
    case 1:
        if (--self->cmdWork[0] == 0) {
            return 1;
        }
        break;
    }
    return 0;
}
