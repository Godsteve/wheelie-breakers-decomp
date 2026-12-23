/* game/story/story_storyscript__800A1980.c: StoryScript_OpStopBgm. Belongs to game/story/story_storyscript.c, kept apart because its declarations differ from its neighbours'. */
/* 800A1980 size 0x40 tested: op 0A; stops bgm handle +90 | live: own script line injected into the running talk: the picture or sound did what the name says */
#include "wb/story.h"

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
