extern void *gSoundManager;
u8 *ScriptReader_GetNext(void *reader);
void SoundManager_Stop(void *manager, void **handle, s32 fadeFrames);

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
