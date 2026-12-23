/* game/story/story_storyscript_part6.c  0x800A2760-0x800A287C. File name and borders are suggestions; see docs/regions/story.md. */
#include "wb/story.h"

u8 *ScriptReader_GetNext(void *reader);
void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);
void StoryScript_SetState(StoryScript *self, u8 state);
extern void *gSoundManager;

/* 800A2760 size 0xF4 tested: on a changed state, sets the fade value for the old and new state | live: off at start: state stays 0, no op runs */
/* Changes the state of the story script. State 2 ends the scene: fade to black and music out, both in 60
 * frames. */
void StoryScript_SetState(StoryScript *self, u8 state) {
    if (self->state != state) {
        switch (state) {
        case 2:
            self->fade = 0.0f;
            /* If command 2 or 3 is running, go on from the fade value it has reached (2 = fade out, 3 = fade in). */
            switch (*ScriptReader_GetNext(self->reader)) {
            case 2:
                self->fade = self->cmdWork[0];
                break;
            case 3:
                self->fade = self->cmdWork[0];
                break;
            }
            self->fadeStep = (255.0f - self->fade) / 60.0f;
            {
                void *manager = gSoundManager;

                if (self->bgmHandle != NULL) {
                    SoundManager_Stop(manager, &self->bgmHandle, 60);
                }
            }
            break;
        }
        self->state = state;
    }
}

/* 800A2854 size 0x28 proven: static init: copies the null member pointer into entry 0D */
extern void *lbl_80260BD8[3];
typedef struct MemberFuncPtr {
    s32 thisDelta;
    s32 vtableIndex;
    void *func;
} MemberFuncPtr;
extern MemberFuncPtr sStoryScriptOpTable[26];

/* Fills in one entry of the command table at program start: the function for command 13. */
void StoryScript_InitOpTable(void) {
    sStoryScriptOpTable[13] = *(MemberFuncPtr *)lbl_80260BD8;
}
