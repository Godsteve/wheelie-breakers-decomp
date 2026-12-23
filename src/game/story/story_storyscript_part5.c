/* game/story/story_storyscript_part5.c  0x800A19C0-0x800A1ACC. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"


/* 800A19C0 size 0xB4 tested: live test: Code: it plays a plain sound id and waits for its end. Sound 0x4D9 is SE_EVNT_DWHEEL_COME_02 in the sound list. It fits its neighbour OpQueueSe. I did not scan the scripts again. | was Stor */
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

/* 800A1A74 size 0x58 tested: op 0F; fills a free entry of the 16-entry SE queue with id and delay | live: entry with delay is counted down, then the sound plays */
typedef struct ScriptSeCmd {
    u8 op;
    u8 unk1[3];
    s32 soundId; /* 0x4 */
    s32 delay;   /* 0x8 */
} ScriptSeCmd;

/* Story command: plays a sound after a delay, without holding up the script. The list has room for 16 sounds. */
s32 StoryScript_OpQueueSe(StoryScript *self, ScriptSeCmd *cmd) {
    ScriptSeEntry *entry;
    s32 i;

    /* No sound. This returns 0, so the command would be called again and again. */
    if (cmd->soundId == -1) {
        return 0;
    }
    entry = self->seQueue;
    for (i = 0; i < 16; i++, entry++) {
        if (entry->active == 0) {
            entry->active = 1;
            entry->soundId = cmd->soundId;
            entry->delay = cmd->delay;
            break;
        }
    }
    return 1;
}
