extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */
typedef struct ScriptVoiceCmd {
    u8 op;
    u8 unk1[3];
    s32 soundId; /* 0x4 */
} ScriptVoiceCmd;
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 playParam, f32 volume, f32 pitch);
s32 SoundManager_IsPlaying(void *manager, void *handle);

/* Story command: plays a sound and waits until it is over. Sound -1 plays nothing. */
s32 StoryScript_OpPlaySeWait(StoryScript *self, ScriptVoiceCmd *cmd) {
    void *manager = gSoundManager;

    switch (self->cmdStep) {
    case 0:
        if (cmd->soundId == -1) {
            self->cmdStep = 1;
            return 0;
        }
        SoundManager_Play(manager, cmd->soundId, &self->cmdWork[3], 0, 0, lbl_803B2FA8, 1.0f);
        self->cmdStep = 1;
        return 0;
    case 1:
        return SoundManager_IsPlaying(manager, &self->cmdWork[3]) != 1;
    }
    return 1;
}
