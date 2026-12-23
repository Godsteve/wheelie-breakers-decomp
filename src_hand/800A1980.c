extern void *gSoundManager;
typedef struct ScriptFadeCmd {
    u8 op;
    u8 unk1;
    u8 frames; /* 0x2 */
} ScriptFadeCmd;
void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);

/* Story command: fades the music out over the given number of frames. */
s32 StoryScript_OpStopBgm(StoryScript *self, ScriptFadeCmd *cmd) {
    void *manager = gSoundManager;
    if (self->bgmHandle != NULL) {
        SoundManager_Stop(manager, &self->bgmHandle, cmd->frames);
    }
    return 1;
}
