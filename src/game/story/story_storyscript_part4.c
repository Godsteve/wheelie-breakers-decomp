/* game/story/story_storyscript_part4.c  0x800A1840-0x800A1980. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

void CScriptChr_SetFace(void *arg0, u8 arg1);
s32 Pad_IsTrig(s32 arg0, s32 arg1, u16 arg2);
s32 StoryScript_OpSetFace(StoryScript *self, void *arg1);
void StoryScript_OpWaitButton(void);
extern void *gGameData;
extern s32 g_padManager;

/* 800A1840 size 0x50 proven: op 11; counts down byte +2 */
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

/* 800A1890 size 0x48 tested: op 08; face number to character | live: own script line injected into the running talk: the picture or sound did what the name says */
s32 StoryScript_OpSetFace(StoryScript *self, void *arg1) {
    void *temp_r3;

    temp_r3 = self->chrs[M2C_FIELD(arg1, u8 *, 2)];
    if (temp_r3 == NULL) {
        return 1;
    }
    CScriptChr_SetFace(temp_r3, M2C_FIELD(arg1, u8 *, 3));
    return 1;
}

/* 800A18D8 size 0x14 proven: op 10; returns the A button trigger */
void StoryScript_OpWaitButton(void) {
    Pad_IsTrig(g_padManager, M2C_FIELD(gGameData, s32 *, 0x7B38), 0x800U);
}

/* 800A18EC size 0x94 tested: op 09; starts bgm handle +90 | live: own script line injected into the running talk: the picture or sound did what the name says */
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
