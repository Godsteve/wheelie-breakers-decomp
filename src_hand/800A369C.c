typedef struct WindowAnm {
    u8 unk0[0x20];
    s32 frameCount; /* 0x20 */
} WindowAnm;
u8 ScriptTextLine_IsFinished(ScriptTextLine *self);
void ScriptTextLine_Update(ScriptTextLine *self);
s32 Anm_IsEnd(void *anm);
f32 Anm_GetFrame(void *anm);

#pragma cplusplus on
extern "C" {
/* Runs the message window for one frame. State 0 is idle, 1 opening and showing text, 2 closing. */
void CScriptTextWindow_Update(CScriptTextWindow *self) {
    f32 alpha = 1.0f;
    u8 update = 1;

    switch (self->base.state) {
    case 0:
        break;
    case 1: {
        s32 finished = 0;

        for (s32 i = 0; i < self->lineCount; i++) {
            /* Count the lines whose text is complete. */
            finished += ScriptTextLine_IsFinished(&self->lines[i]);
        }
        switch (self->unk20) {
        case 0:
            /* Step 0: wait until the window is open. Step 1 then waits for the text. */
            if (Anm_IsEnd(self->anims[0])) {
                self->opened = 1;
                if ((u8)finished == self->lineCount) {
                    self->base.state = 0;
                } else {
                    self->unk20 = 1;
                }
                update = 0;
            }
            break;
        case 1:
            if ((u8)finished == self->lineCount) {
                self->base.state = 0;
            }
            break;
        }
        break;
    }
    case 2:
        /* While closing, the alpha of the text follows the frame of the animation. */
        alpha = Anm_GetFrame(self->anims[1]);
        alpha = alpha / ((WindowAnm *)self->anims[1])->frameCount;
        if (Anm_IsEnd(self->anims[1])) {
            self->base.state = 0;
        }
        break;
    }
    /* Update the lines, except in the frame in which the window has just opened. */
    if (update == 1) {
        for (s32 i = 0; i < self->lineCount; i++) {
            self->lines[i].a = 255.0f * alpha;
            ScriptTextLine_Update(&self->lines[i]);
        }
    }
}
}
#pragma cplusplus reset
