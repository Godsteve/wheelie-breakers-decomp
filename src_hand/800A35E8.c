void *Anm_GetObj(void *anm);
void Anm_Restart(void *anm);
void Anm_SetRate(void *anm, f32 rate);
void Anm_Stop(void *anm);
void Model_SetAnim(void *model, void *animObj);

/* Closes the message window with visible 0, or plays its opening animation again with 1. Does nothing without
 * text lines. */
void CScriptTextWindow_Close(CScriptTextWindow *self, s32 visible) {
    if (self->lineCount != 0) {
        self->base.visible = visible;
        if (visible == 0) {
            /* State 2 = closing; animation 1 belongs to it. */
            self->base.state = 2;
            Anm_Stop(self->anims[1]);
            Anm_SetRate(self->anims[1], 1.0f);
            Anm_Restart(self->anims[1]);
            Model_SetAnim(self->base.model, Anm_GetObj(self->anims[1]));
        } else {
            self->base.state = 1;
            Anm_Stop(self->anims[0]);
            Anm_SetRate(self->anims[0], 1.0f);
            Anm_Restart(self->anims[0]);
            Model_SetAnim(self->base.model, Anm_GetObj(self->anims[0]));
        }
    }
}
