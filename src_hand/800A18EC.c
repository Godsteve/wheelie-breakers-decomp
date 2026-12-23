extern void *gSoundManager;
extern const f32 lbl_803B2FA8; /* default volume */
typedef struct ScriptBgmCmd {
    u8 op;
    u8 unk1[3];
    s32 soundId; /* 0x4 */
} ScriptBgmCmd;
void SoundManager_Play(void *manager, s32 soundId, void *handle, s32 loop, s32 playParam, f32 volume, f32 pitch);
void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);

/* Story command: starts new music and fades the old one out over 10 frames. Sound -1 changes nothing. */
s32 StoryScript_OpPlayBgm(StoryScript *self, ScriptBgmCmd *cmd) {
    void *manager;

    if (cmd->soundId == -1) {
        return 1;
    }
    manager = gSoundManager;
    if (self->bgmHandle != NULL) {
        SoundManager_Stop(manager, &self->bgmHandle, 10);
    }
    SoundManager_Play(manager, cmd->soundId, &self->bgmHandle, 0, 0, lbl_803B2FA8, 1.0f);
    return 1;
}
